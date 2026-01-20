#include "dummy.h"
#include "inverterrepository.h"

Dummy::Dummy(const InverterSettings& settings, const QJsonObject& def, QObject* parent)
    : Inverter(settings, def) {
    Q_UNUSED(parent)
    setSensors(createSensorList(def));
}

bool Dummy::connectDevice() {
    emit connected();
    return true;
}

const QVector<Sensor> Dummy::createSensorList(const QJsonObject& def) const {
    const auto map = def["map"].toArray();
    QVector<Sensor> ret;

	for (const auto & item : map) {
		const auto obj = item.toObject();
		Sensor sensor(obj);
		if (sensor.name().isEmpty()) {
			qWarning() << "Sensor name is empty";
			continue;
		}

        if (sensor.scalingFactor() == 0.0f) {
			qWarning() << "Sensor scaling factor is zero for sensor:" << sensor.name();
			continue;
        }

		if (sensor.address() == -1) {
			qWarning() << "Sensor address is -1 for sensor:" << sensor.name();
			continue;
		}

		if (sensor.type() == SensorDataType::INVALID) {
			qWarning() << "Sensor type is invalid for sensor:" << sensor.name();
			continue;
		}

		ret.push_back(sensor);
	}

    return ret;
}

double Dummy::sensorValue(const /*signed*/ qint16 data, double scale) const {
    return static_cast<double>(data) * scale;
}

double Dummy::sensorValue(const /*unsigned*/ quint16 data, double scale) const {
    return static_cast<double>(data) * scale;
}

double Dummy::sensorValue(const /*signed*/ qint16 low, const qint16 high, double scale) const {
    SensorData tmp;
    tmp.words.low = low;
    tmp.words.high = high;
    return static_cast<double>(tmp.data) * scale;
}

void Dummy::disconnectDevice() {
    emit disconnected();
}

double Dummy::genValue(const Sensor& sensor) const {
	qDebug() << "Generating value for sensor" << sensor.name();
    switch (sensor.type()) {
    case SensorDataType::SHORT:
        return sensorValue(generateRandom<short>(), sensor.scalingFactor());
    case SensorDataType::USHORT:
        return sensorValue(generateRandom<unsigned short>(), sensor.scalingFactor());
    case SensorDataType::SSHORT:
        return sensorValue(generateRandom<short>(), sensor.scalingFactor());
    case SensorDataType::DWORD:
        return sensorValue(generateRandom<short>(), generateRandom<short>(), sensor.scalingFactor());
    }

	return 0.0;
}

void Dummy::readById(const QString& uid) {
	qDebug() << "Dummy::readById(const QString& uid)";
	for (const auto& sensor : sensors()) {
		if (sensor.uniqueId() == uid) {
			data()[sensor.uniqueId()] = genValue(sensor);
			emit sensorUpdated(sensor, data()[sensor.uniqueId()].toDouble());
			return;
		}
	}
	qDebug() << "Sensor with unique ID" << uid << "not found";
}

bool Dummy::readReport() {
    qDebug() << "Performing read request";

    for (const auto& sensor : sensors()) {
		data()[sensor.uniqueId()] = genValue(sensor);
    }

    emit reportReady(data());

    return true;
}
