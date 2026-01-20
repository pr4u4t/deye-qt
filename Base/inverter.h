#ifndef INVERTER_H
#define INVERTER_H

#include <QObject>
#include <QJsonObject>
#include <QEventLoop>
#include <QTimer>

#include "settings.h"

enum class SensorDataType {
    SHORT = 0,
    USHORT,
    SSHORT,
    DWORD,
    INVALID
};

struct dshort {
    qint16 low;
    qint16 high;
};

union SensorData {
    float result;
    qint32 data;
    dshort words;
};

struct Sensor {
    Q_GADGET

public:
    QString m_name;
    QString m_unit;
    QString m_deviceClass;
    QString m_topicSuffix;
    QString m_uniqueId;
    double m_scalingFactor = 0.0;
    int m_address = -1;
	SensorDataType m_type = SensorDataType::INVALID;


    Sensor(const QString& name, const QString& unit, const QString& dclass, const QString& tsuffix, 
        const QString& uid, float factor, int addr, SensorDataType type) 
        : m_name(name)
        , m_unit(unit)
        , m_deviceClass(dclass)
        , m_topicSuffix(tsuffix)
        , m_uniqueId(uid)
        , m_scalingFactor(factor)
        , m_address(addr)
        , m_type(type) {
    }

    Sensor(const QJsonObject& json) {
		qDebug() << "Sensor::Sensor(const QJsonObject& json)";
        qDebug() << json;

        if (json.contains("name")) {
            m_name = json["name"].toString();
        }

        if (json.contains("unit")) {
            m_unit = json["unit"].toString();
        }

        if (json.contains("device_class")) {
            m_deviceClass = json["device_class"].toString();
        }

        if (json.contains("id")) {
            m_topicSuffix = json["id"].toString();
        }

        if (json.contains("unique_id")) {
            m_uniqueId = json["unique_id"].toString();
        }

        if (json.contains("scale_factor")) {
			if (json["scale_factor"].isDouble() == true) {
                m_scalingFactor = json["scale_factor"].toDouble();
            } else if (json["scale_factor"].isString() == true) {
				bool ok;
				const double value = json["scale_factor"].toString().toDouble(&ok);
				if (ok) {
					m_scalingFactor = value;
				} else {
					qWarning() << "Invalid scale factor value:" << json["scale_factor"].toString();
				}
			} else {
				qWarning() << "Invalid scale factor type:" << json["scale_factor"].type();
            }
            
        }

        if (json.contains("register")) {
            //m_address = json["register"].toInt();
			if (json["register"].isDouble() == true) {
				m_address = json["register"].toInt();
			} else if (json["register"].isString() == true) {
				bool ok;
				const int value = json["register"].toString().toInt(&ok);
				if (ok) {
					m_address = value;
				} else {
					qWarning() << "Invalid register value:" << json["register"].toString();
				}
			} else {
				qWarning() << "Invalid register type:" << json["register"].type();
			}
        }

        if (json.contains("data_type")) {
            const QString typeStr = json["data_type"].toString();
            m_type = stringToSensorDataType(typeStr);
        }
    }

    QString name() const { return m_name; }
    QString unit() const { return m_unit; }
    QString deviceClass() const { return m_deviceClass; }
    QString topicSuffix() const { return m_topicSuffix; }
    QString uniqueId() const { return m_uniqueId; }

    // Numeric and enum getters returning by value
    double scalingFactor() const { return m_scalingFactor; }
    int address() const { return m_address; }
    SensorDataType type() const { return m_type; }

    QString typeString(SensorDataType type) const {
        switch (type) {
        case SensorDataType::SSHORT:
            return "signed short";
        case SensorDataType::SHORT:
            return "short";
        case SensorDataType::USHORT:
            return "unsigned short";
        case SensorDataType::DWORD:
            return "dword";
        }

        return "unknown type";
    }

    int typeLength() const {
		switch (m_type) {
		case SensorDataType::SSHORT:
		case SensorDataType::SHORT:
        case SensorDataType::USHORT:
			return 1;
		case SensorDataType::DWORD:
			return 2;
		}
		return 0;
    }

    QString toString() const {
        return QString("DeyeSensor { "
            "name: '%1', "
            "unit: '%2', "
            "deviceClass: '%3', "
            "topicSuffix: '%4', "
            "uniqueId: '%5', "
            "scalingFactor: %6, "
            "address: %7, "
            "type: %8 }")
            .arg(name())
            .arg(unit())
            .arg(deviceClass())
            .arg(topicSuffix())
            .arg(uniqueId())
            .arg(scalingFactor())
            .arg(address())
            .arg(typeString(type()));
    }

    friend QDebug operator<<(QDebug debug, const Sensor& sensor) {
        QDebugStateSaver saver(debug);
        debug.nospace() << sensor.toString();
        return debug;
    }

    QJsonObject toJson() const {
        return {
            {"name", name()},
            {"unit", unit()},
            {"device_class", deviceClass()},
            {"topic_suffix", topicSuffix()},
            {"unique_id", uniqueId()},
            {"scaling_factor", scalingFactor()},
            {"address", address()},
            {"type", typeString(type())}
        };
    }

private:
	SensorDataType stringToSensorDataType(const QString& typeStr) const {
        if (typeStr.toLower() == "short") {
            return SensorDataType::SHORT;
        }

        if (typeStr.toLower() == "ushort") {
            return SensorDataType::USHORT;
        }

        if (typeStr.toLower() == "sshort") {
            return SensorDataType::SSHORT;
        }

        if (typeStr.toLower() == "dword") {
            return SensorDataType::DWORD;
        }

		return SensorDataType::SHORT; // Default or error case
	}
};

class Inverter : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString manufacturer READ manufacturer)
    Q_PROPERTY(QString model READ model)
    Q_PROPERTY(QString path READ path)
	Q_PROPERTY(QString instance READ instance)
    Q_PROPERTY(QString uuid READ uuid)

public:
    Inverter(const InverterSettings& settings, const QJsonObject& def);
    
	Inverter(const QJsonObject& def);

    virtual ~Inverter() = default;

    Q_INVOKABLE virtual bool connectDevice() = 0;

    Q_INVOKABLE virtual void disconnectDevice() = 0;

    Q_INVOKABLE virtual bool readReport() = 0;

	Q_INVOKABLE virtual bool isConnected() const = 0;

    Q_INVOKABLE QString manufacturer() const;

    Q_INVOKABLE QString model() const;

    Q_INVOKABLE QString path() const;

	Q_INVOKABLE QString instance() const;

    Q_INVOKABLE virtual bool isBusy() const = 0;

	Q_INVOKABLE virtual void readById(const QString& uid) = 0;

	Q_INVOKABLE QString uuid() const;

    const QJsonObject& report() const;

    const QVector<Sensor>& sensors() const;

    const InverterSettings& settings() const;
	
    virtual QString errorString() const = 0;

    //add timeout
    virtual QJsonObject execReport() {
		QEventLoop loop;
		QTimer::singleShot(m_settings.reportTimeout(), &loop, &QEventLoop::quit);
		connect(this, &Inverter::reportReady, &loop, &QEventLoop::quit);
		readReport();
        loop.exec();
		return report();
    }

signals:
    void reportReady(const QJsonObject& report);

	void connected() const;

	void disconnected() const;

	void error(const QString& error) const;

	void sensorUpdated(const Sensor& sensor, const QVariant& value) const;

protected:
    
    QJsonObject& data();

    void setSensors(const QVector<Sensor>& sensors);

private:
    QJsonObject m_report;
    QVector<Sensor> m_dict;
	InverterSettings m_settings;
	QJsonObject m_def;
    QString m_uuid;
};

//Q_DECLARE_INTERFACE(Inverter, "pl.ntsystems.Inverter/1.0")

#endif // INVERTER_H