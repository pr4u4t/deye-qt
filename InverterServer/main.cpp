#include <QCoreApplication>
#include <modbusinverter.h>
#include <QDebug>
#include <QDir>
#include <QMutex>
#include <QJsonDocument>
#include <QtRemoteObjects/QRemoteObjectHost>

#include <inverterrepository.h>
#include <serialmanager.h>
#include <udpdiscoveryserver.h>
#include <inverterrepositoryserver.h>

// Global file pointer and mutex for thread safety
QFile* logFile = nullptr;
QMutex logMutex;

// Custom message handler that redirects to log file
void customMessageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg) {
    // Lock for thread safety when writing to the file
    QMutexLocker locker(&logMutex);

    if (!logFile || !logFile->isOpen()) {
        return;
    }

    QTextStream out(logFile);
    const QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");

    // Format based on message type
    QString msgType;
    switch (type) {
    case QtDebugMsg:
        msgType = "Debug";
        break;
    case QtInfoMsg:
        msgType = "Info";
        break;
    case QtWarningMsg:
        msgType = "Warning";
        break;
    case QtCriticalMsg:
        msgType = "Critical";
        break;
    case QtFatalMsg:
        msgType = "Fatal";
        break;
    }

    // Format the log line

    const QString formattedMsg = QString("%1 [%2] (%3:%4, %5): %6")
        .arg(timestamp)
        .arg(msgType)
        .arg(context.file ? context.file : "")
        .arg(context.line)
        .arg(context.function ? context.function : "")
        .arg(msg);

    out << formattedMsg << Qt::endl;

    // Ensure it's written immediately
    logFile->flush();

    // If fatal, we should abort
    if (type == QtFatalMsg) {
        abort();
    }
}

// Setup function to be called at application startup
bool setupLogFile(const QString& filePath = QString()) {
    // Cleanup any existing log file
    if (logFile) {
        logFile->close();
        delete logFile;
    }

    // Determine log file path
    QString logPath;
    if (filePath.isEmpty()) {
        // Default log file location if none specified
        QDir appDir = QDir::current();
        logPath = appDir.filePath("application.log");
    } else {
        logPath = filePath;
    }

    // Create and open the log file
    logFile = new QFile(logPath);
    if (!logFile->open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        delete logFile;
        logFile = nullptr;
        return false;
    }

    // Install the custom handler
    qInstallMessageHandler(customMessageHandler);

    // Log startup message
    qInfo() << "Log file initialized";
    return true;
}

// Cleanup function to be called before application shutdown
void closeLogFile() {
    if (logFile) {
        qInfo() << "Closing log file";
        QMutexLocker locker(&logMutex);

        // Restore default handler
        qInstallMessageHandler(nullptr);

        logFile->close();
        delete logFile;
        logFile = nullptr;
    }
}

bool saveState(const QString& path, const QJsonObject& state) {
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file for saving state:" << file.errorString();
        return false;
    }
    QTextStream out(&file);
    out << QJsonDocument(state).toJson();
    file.close();
    return true;
}

bool loadState(const QString& path, QJsonObject& state) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file for loading state:" << file.errorString();
        return false;
    }
    QTextStream in(&file);
    QString jsonContent = in.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(jsonContent.toUtf8());
    if (doc.isNull()) {
        qDebug() << "Failed to parse JSON content";
        return false;
    }

    if (!doc.isObject()) {
        qDebug() << "JSON content is not an object";
        return false;
    }

    state = doc.object();
    return true;
}

int main(int argc, char* argv[]) {
    qputenv("QT_REMOTEOBJECTS_DEBUG", "1");
    QCoreApplication app(argc, argv);
  
    QLoggingCategory::setFilterRules("qt.remoteobjects.*=true");

    const QString logFilePath = QCoreApplication::applicationDirPath() + "/inverterserver.log";

    setupLogFile(logFilePath);

    qDebug() << "\n"
        << "**********************************************************************" << "\n"
        << "* Starting Inverter Server Application                              *" << "\n"
        << "**********************************************************************" << "\n";

    qDebug() << "Application Directory:" << QCoreApplication::applicationDirPath();

    const QString rpath = QCoreApplication::applicationDirPath() + "/inverters";


    auto repo = InverterRepository::instance(rpath);
    if (repo == nullptr) {
        qDebug() << "Failed to create InverterRepository";
        return -1;
    }
    QJsonObject state;
    if (loadState(QCoreApplication::applicationDirPath() + "/state.json", state) == true) {
        qDebug() << "Loaded state";
        repo->restoreState(state);
        qDebug() << "Inverters restored: " << repo->inverters().size();
    } else {
        qDebug() << "No state file found, starting with empty state";
    }

    auto discovery = new UdpDiscoveryServer(nullptr, 9001, 45454, "Voltron", "1.0.0", 5000);
    discovery->start();

    // Create server wrapper
    InverterRepositoryServer server(repo);

    // Set up remote host
    QRemoteObjectHost host;
    host.setHostUrl(QUrl("tcp://0.0.0.0:55555"));
    if (server.enableRemoting(&host) == false) {
		qDebug() << "Failed to enable remoting on host";
		return -1;
    }
    
	qDebug() << "Remote object server is running at" << host.hostUrl();

    auto ret = app.exec();

    state = repo->state();
    qDebug() << "State:" << state;
    saveState("state.json", state);
    return ret;
}
