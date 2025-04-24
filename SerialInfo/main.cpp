#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <serialmanager.h>

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);

    SerialPortManager manager;

    QQmlApplicationEngine engine;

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