#include <QVariant>
#include <QTimer>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QMqttClient>
#include <QDir>
#include <QFileInfo>

#include "main.h"
#include "utils.h"
#include "output.h"
#include "httpserver.h"
#include "mqttclient.h"

bool config_load(const QString &path, QJsonObject &config) {
    qDebug() << "bool Config_load(const QString &path, QJsonObject &config)";
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Failed to open config file:" << path;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

	qDebug() << "Config contents: " << data;

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        qWarning() << "Invalid JSON format in config file.";
        return false;
    }

    config = doc.object();
    qDebug() << "json settings: " << config;
    return true;
}

void debug_arguments(int& argc, char** argv) {
    qDebug() << "<<<<<<<<<<< Arguments";
    for (int j = 0; j < argc; ++j) {
        qDebug() << "argument:" << argv[j];
    }
    qDebug() << ">>>>>>>>>>>";
}

Inverter* choose_driver(const InverterSettings& settings) {
    

    return nullptr;
}

void setup_parser(QCommandLineParser& parser) {
    qDebug() << "void setup_parser(QCommandLineParser& parser)";
    parser.setApplicationDescription("Deye Modbus Client");
    parser.addHelpOption();
    parser.addVersionOption();

    parser.addOption({ {"e", "verbosity"}, "Set verbosity level (0-3).", "verbosity" });
    parser.addOption({ {"c", "config"}, "Configuration file path", "config" });
}

void load_settings(Settings& settings, const QCommandLineParser& parser) {
    qDebug() << "void load_settings(Settings& settings, const QCommandLineParser& parser)";
    const auto conf = parser.value("config");

    if (conf.size() > 0) {
        qInfo() << "Reading configuration from file";
        QJsonObject cnf;
        if (config_load(conf, cnf) == true) {
            settings.fillFromJson(cnf);
            qDebug() << "Configuration from file: " << settings;
        } else {
            qDebug() << "Configuration file not found: " << settings;
        }
    } else {
        qDebug() << "Configuration file path empty";
    }
}

void set_logger_verbosity(const Settings& settings) {
    qDebug() << "void set_logger_verbosity(const Settings& settings)";
    switch (settings.verbosity()) {
        case 0: // Silent
            QLoggingCategory::setFilterRules("*.debug=false;*.warning=false");
            break;
        case 1: // Minimal
            QLoggingCategory::setFilterRules("*.debug=false;*.warning=true");
            break;
        case 2: // Medium
            QLoggingCategory::setFilterRules("*.debug=true;qt.*.debug=false");
            break;
        case 3: // Maximum
            QLoggingCategory::setFilterRules("*.debug=true");
            break;
    }
}

void single_run(Inverter* inv, const Settings& settings, QTimer& timer, QVector<Output*>& outputs) {
    qDebug() << "void single_run(Inverter* inv, const Settings& settings)";
    Q_UNUSED(settings)
    Q_UNUSED(timer)
    Q_UNUSED(outputs)

    qDebug() << "Performing single read";

    QObject::connect(inv, &Inverter::reportReady, [inv](const QJsonObject& report) {
        qInfo().noquote() << "report:" << QString(QJsonDocument(report).toJson());

        QTimer::singleShot(0,QCoreApplication::instance(), QCoreApplication::quit);
    });

    inv->readReport();
}

void loop_run(QVector<Inverter*>& invs, const Settings& settings, QTimer& timer, QVector<Output*>& outputs) {
    qDebug() << "void loop_run(Inverter* inv, const Settings& settings)";

    if (settings.httpserver()) {
        auto server = new HttpServer(settings);
        if (server->init() == false) {
			qCritical() << "Failed to start http server";
			return;
        }
		outputs.push_back(server);
        //QObject::connect(inv, &Inverter::reportReady, server, &HttpServer::update);
    }

    if (settings.mqttclient()) {
		auto mqtt = new MqttClient(settings);
        if (mqtt->init() == false) {
			qCritical() << "Failed to start mqtt client";
            return;
        }
    
        outputs.push_back(mqtt);
        //QObject::connect(inv, &Inverter::reportReady, mqtt, &MqttClient::update);
    }
 
    timer.setInterval(settings.interval());

    /*
    QObject::connect(&timer, &QTimer::timeout, [inv]() {
        qDebug() << "Report:" << QDateTime::currentDateTime().toString();
        inv->readReport();
    });
    */
    timer.start();
}

int main(int argc, char** argv){
    Settings config;
    QCommandLineParser parser;
    QTimer timer;
    QVector<Output*> outputs;
	

    qDebug() << "***************************************************************";
    qDebug() << "*                  STARTING INVERTERS                         *";
    qDebug() << "***************************************************************";

    QCoreApplication app(argc, argv);

    debug_arguments(argc, argv);

    qSetMessagePattern("[%{time yyyyMMdd h:mm:ss.zzz t} %{if-debug}D%{endif}%{if-info}I%{endif}%{if-warning}W%{endif}%{if-critical}C%{endif}%{if-fatal}F%{endif}] %{file}:%{line} - %{message}");

    setup_parser(parser);

    parser.process(app);

    load_settings(config, parser);

    set_logger_verbosity(config);
    
	for (const auto& set : config.inverters()) {
		auto inv = choose_driver(set);
		if (inv == nullptr) {
			qCritical() << "Failed to create Inverter instance... quitting";
			continue;
		}

		if (inv->connectDevice() == false) {
			qCritical() << "Failed to connect to inverter... quitting";
			continue;
		}
		//invs.push_back(inv);
    }

	//if (invs.size() == 0) {
	//	qCritical() << "No inverters found... quitting";
	//	return 1;
	//}
    
    if (config.httpserver()) {
        auto server = new HttpServer(config);
        if (server->init() == false) {
            qCritical() << "Failed to start http server";
            return 2;
        }
        outputs.push_back(server);
    }

    if (config.mqttclient()) {
        auto mqtt = new MqttClient(config);
        if (mqtt->init() == false) {
            qCritical() << "Failed to start mqtt client";
            return 3;
        }

        outputs.push_back(mqtt);
    }

    //for (int i = 0; i < invs.size(); ++i) {
    //    for (int j = 0; j < outputs.size(); ++j) {
	//		QObject::connect(invs[i], &Inverter::reportReady, outputs[j], &Output::update);
    //    }
    //}

    timer.setInterval(config.interval());

    /*
    QObject::connect(&timer, &QTimer::timeout, [invs]() {
        qDebug() << "Report:" << QDateTime::currentDateTime().toString();
        for (int i = 0; i < invs.size(); ++i) {
            invs[i]->readReport();
        }
    });
    */
    timer.start();

    return app.exec();
}
