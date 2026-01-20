#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <udpdiscoveryclient.h>
#include <QJsonDocument>
#include "servicemodel.h"

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    QObject::connect(&engine, &QQmlApplicationEngine::warnings,
        [](const QList<QQmlError>& warnings) {
            for (const QQmlError& error : warnings) {
                qDebug() << "QML Error:" << error.toString();
            }
    });

    auto discoveryClient = UdpDiscoveryClient(nullptr, 45454, "Voltron");
   
	if (!discoveryClient.start()) {
		qWarning() << "Failed to start UDP discovery client";
		return -1;
	}

    ServiceInfoModel* model = new ServiceInfoModel(&discoveryClient);
    engine.rootContext()->setContextProperty("serviceModel", model);

    // Load the QML file
    engine.load(QUrl(QStringLiteral("qrc:/networkfinder.qml")));

    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    return app.exec();
}
