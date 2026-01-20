#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <serialmanager.h>
#include <QJsonDocument>
#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#include <io.h>
#include <fcntl.h>
#endif

int main(int argc, char* argv[]){
    
    QStringList args;
    for (int i = 1; i < argc; ++i) {
        args << argv[i];
    }

    if (args.contains("--help") || args.contains("-h")) {
		qDebug() << "Usage: serialinfo [--no-gui] [--help|-h]\n";
		qDebug() << "Options:";
		qDebug() << "  --no-gui   Run in no-GUI mode.";
		qDebug() << "  --help, -h Show this help message.";
        return 0;
	}

    SerialPortManager manager;

    if (args.contains("--no-gui")) {
#ifdef _WIN32
        // Attach to parent console if available
        if (AttachConsole(ATTACH_PARENT_PROCESS)) {
            freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
            freopen_s((FILE**)stderr, "CONOUT$", "w", stderr);
            freopen_s((FILE**)stdin, "CONIN$", "r", stdin);

            // Sync C++ streams
            std::ios::sync_with_stdio(true);

            // Move to new line (cmd prompt is on same line)
            std::cout << std::endl;
        }
#endif

        auto portsInfo = QJsonDocument(manager.portsInfo()).toJson();
        std::cout << std::string(portsInfo) << std::endl;

#ifdef _WIN32
        auto consoleWindow = GetConsoleWindow();
        std::cout.flush();
        FreeConsole();
        if (consoleWindow) {
            PostMessage(consoleWindow, WM_KEYDOWN, VK_RETURN, 0);
        }
#endif

        return 0;
    }

    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    QObject::connect(&engine, &QQmlApplicationEngine::warnings,
        [](const QList<QQmlError>& warnings) {
            for (const QQmlError& error : warnings) {
                qDebug() << "QML Error:" << error.toString();
            }
        });

    // Expose the SerialPortManager to QML
    engine.rootContext()->setContextProperty("serialPortManager", &manager);

    // Load the QML file
    engine.load(QUrl(QStringLiteral("qrc:/serialinfo.qml")));

    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    // Connect the QML refresh signal to our C++ refresh slot
    QObject* rootObject = engine.rootObjects().first();
    QObject::connect(rootObject, SIGNAL(refreshRequested()),
        &manager, SLOT(refresh()));

    // Set the initial model data
    rootObject->setProperty("serialPortsModel", QVariant::fromValue(manager.portsInfo()));

    // Update the QML model when our data changes
    QObject::connect(&manager, &SerialPortManager::portsInfoChanged, [&]() {
        rootObject->setProperty("serialPortsModel", QVariant::fromValue(manager.portsInfo()));
    });

    return app.exec();
}