#include <QApplication>
#include <QQmlApplicationEngine>
#include <modbusinverter.h>
#include <QDebug>
#include <QDir>
#include <QQuickStyle>
#include <QMutex>
#include <QJsonDocument>
#include <QIcon>
#include <QQuickItem>

#include "inverterrepositoryclient.h"
#include <udpdiscoveryserver.h>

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
    }
    else {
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

int main(int argc, char *argv[]){
    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));
    qputenv("QT_REMOTEOBJECTS_DEBUG", "1");
    //QCoreApplication::setAttribute(Qt::AA_SynthesizeTouchForUnhandledMouseEvents, true);
    //QCoreApplication::setAttribute(Qt::AA_SynthesizeMouseForUnhandledTouchEvents, true);
    //QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling, true);

    QGuiApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/InverterDesktop/logo.png"));

	const QString logFilePath = QApplication::applicationDirPath() + "/inverterremote.log";

    setupLogFile(logFilePath);

    qDebug() << "\n"
             << "**********************************************************************" << "\n"
		     << "* Starting Inverter Desktop Application                              *" << "\n"
             << "**********************************************************************" << "\n";

    qDebug() << "Input Method:" << QGuiApplication::inputMethod();

	qDebug() << "Application Directory:" << QApplication::applicationDirPath();

    const QString rpath = QApplication::applicationDirPath() + "/inverters";
    
    //force virtual keyboard
    //QObject::connect(&app, &QGuiApplication::focusObjectChanged, []() {
    //    QObject* focusObj = QGuiApplication::focusObject();
    //
    //    if (auto item = qobject_cast<QQuickItem*>(focusObj)) {
    //        if (item->property("inputMethodHints").isValid()) {
    //            QGuiApplication::inputMethod()->show();
    //        }
    //    }
    //});


    //auto repo = new InvertersQml(rpath);
    QLoggingCategory::setFilterRules("qt.remoteobjects.*=true");
    InverterRepositoryClient client;

    QObject::connect(&client, &InverterRepositoryClient::connected, [&client]() {
        qDebug() << "Connected to server!";
        //qDebug() << client.path();
		/*QTimer::singleShot(1000, [&client]() {
            
            //Q_INVOKABLE QString create(const QString & manufacturer, const QString & model, const QString & name);
            //Q_INVOKABLE QString createFromSettings(const QJsonObject & settings, const QString & manufacturer, const QString & model);
            //Q_INVOKABLE void remove(const QString & name);
			const auto exists = client.exists("deye");
			qDebug() << "Inverter 'deye' exists:" << exists;
            
            const auto inverters = client.inverterList();
            qDebug() << "Inverters available:" << inverters;

            const auto names = client.names();
            qDebug() << "Names:" << names;

            const auto definitions = client.definitions();
			qDebug() << "Definitions:" << definitions;

            const auto manufacturers = client.manufacturers();
			qDebug() << "Manufacturers:" << manufacturers;

			const auto models = client.models("deye");
			qDebug() << "Models for deye:" << models;

			const auto path = client.path();
			qDebug() << "Repository path:" << path;

            // Inverter operations
            const auto info = client.getInverterInfo("deye");
            qDebug() << "Inverter info:" << info;

			const auto report = client.getInverterReport("deye");
			qDebug() << "Inverter report:" << report;

			const auto connected = client.connectInverter("deye");
			qDebug() << "Inverter 'deye' connected:" << connected;

            //Q_INVOKABLE void disconnectInverter(const QString & name);
			const auto reportSuccess = client.readInverterReport("deye");
			qDebug() << "Inverter 'deye' report read success:" << reportSuccess;

			const auto isConnected = client.isInverterConnected("deye");
			qDebug() << "Inverter 'deye' is connected:" << isConnected;

			const auto isBusy = client.isInverterBusy("deye");
			qDebug() << "Inverter 'deye' is busy:" << isBusy;

			const auto error = client.getInverterError("deye");
			qDebug() << "Inverter 'deye' error:" << error;

            //Q_INVOKABLE void readInverterById(const QString & name, const QString & uid);
			const auto execReport = client.execInverterReport("deye");
			qDebug() << "Inverter 'deye' exec report:" << execReport;
		});
        */
    });
    
    QObject::connect(&client, &InverterRepositoryClient::inverterCreated,
        [](const QString& name) {
            qDebug() << "Inverter created:" << name;
    });

    if (client.connectToHost(QUrl("tcp://192.168.39.125:55555")) == false) {
        qDebug() << "Failed to connect to server";
		return -1;
    }
    
    QObject::connect(&client, &InverterRepositoryClient::initialized, [&client]() {
        qDebug() << "Initialized";
    });
    

	// Set the InverterRepository instance
	// This is a singleton pattern, so we set the instance globally
	// and also register it with QML for use in QML files
	//InverterRepository::setInstance(repo);
    qmlRegisterSingletonInstance<InverterRepositoryClient>("Inverter", 1, 0, "InverterRepository", &client);
    //SerialPortManager ports;
	//qmlRegisterSingletonInstance<SerialPortManager>("Inverter", 1, 0, "SerialPortManager", &ports);
    
    QQuickStyle::setStyle("Material");

    QQmlApplicationEngine engine;


    engine.addImportPath(QApplication::applicationDirPath() + "/InverterHMI/InverterHMIContent");
    engine.addImportPath(QApplication::applicationDirPath() + "/InverterHMI/InverterHMI");
    engine.addImportPath(QApplication::applicationDirPath() + "/InverterHMI");

    qDebug() << "QML Import Paths:";
    for (const QString& path : engine.importPathList()) {
        qDebug() << " - " << path;
    }

    // Connect to the warnings signal to capture errors and warnings
    QObject::connect(&engine, &QQmlApplicationEngine::warnings,
        [](const QList<QQmlError>& warnings) {
            for (const QQmlError& error : warnings) {
                qDebug() << "QML Error:" << error.toString();
            }
    });

    const QString path = QApplication::applicationDirPath()+"/InverterHMI/InverterHMIContent/App.qml"; //QFile::exists("InverterHMI") ? "InverterHMI/InverterHMIContent/App.qml"
                                                      //: QDir::currentPath() + "/../InverterHMI/InverterHMIContent/App.qml";
	if (QFile::exists(path) == false) {
		qDebug() << "QML file not found:" << path;
		return -2;
	}

    engine.load(QUrl::fromLocalFile(path));
    if (engine.rootObjects().isEmpty()) {
        qDebug() << "Failed to load QML file";
        return -3;
    }
    
    /*
    auto discovery = new UdpDiscoveryServer(nullptr, 9001, 45454, "Voltron", "1.0.0", 5000);
    discovery->start();
    */
    return app.exec();
}
