// Copyright (C) 2017 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "mainwindow.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QCommandLineOption>
#include <QLoggingCategory>
#include <QFile>
#include <QMutex>
#include <QTextStream>
#include <QDir>
#include <QTextEdit>
#include <QSettings>

using namespace Qt::StringLiterals;

// Global file pointer and mutex for thread safety
QFile* logFile = nullptr;
QMutex logMutex;
QTextEdit* logView = nullptr;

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

    if (logView != nullptr) {
        QMetaObject::invokeMethod(logView, "append", Qt::QueuedConnection,
            Q_ARG(QString, formattedMsg));
    }

    // Ensure it's written immediately
    logFile->flush();

    // If fatal, we should abort
    if (type == QtFatalMsg) {
        abort();
    }
}

// Setup function to be called at application startup
bool setupLogFile(const QString& filePath = QString()){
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

int main(int argc, char *argv[]){
    QApplication a(argc, argv);
    a.setQuitOnLastWindowClosed(true);
    a.setWindowIcon(QIcon(":/logo.png"));
    setupLogFile("modbustester.log");

    QCommandLineParser parser;
    parser.setApplicationDescription(u"Modbus Tester"_s);
    parser.addHelpOption();
    parser.addVersionOption();
    QCommandLineOption verboseOption(u"verbose"_s, u"Verbose mode"_s);
    parser.addOption(verboseOption);
    parser.process(a);

    if (parser.isSet(verboseOption)) {
        QLoggingCategory::setFilterRules(u"qt.modbus* = true"_s);
    }

    MainWindow w;
    w.setWindowIcon(QIcon(":/logo.png"));
    logView = w.logView();
    w.show();

    w << "Ready";

    int result = a.exec();
    closeLogFile();
    return result;
}
