#include "inverter.h"

Inverter::Inverter(const InverterSettings& settings, const QJsonObject& def)
    : m_settings(settings)
    , m_def(def) {
}

Inverter::Inverter(const QJsonObject& def)
	: m_def(def) {
}

QString Inverter::manufacturer() const {
    return m_def["manufacturer"].toString();
}

QString Inverter::model() const {
    return m_def["model"].toString();
}

QString Inverter::uuid() const {
    return m_uuid;
}
const QJsonObject& Inverter::report() const {
    return m_report;
}

const QVector<Sensor>& Inverter::sensors() const {
    return m_dict;
}

const InverterSettings& Inverter::settings() const {
    return m_settings;
}

QJsonObject& Inverter::data() {
    return m_report;
}

void Inverter::setSensors(const QVector<Sensor>& sensors) {
    m_dict = sensors;
}

Q_INVOKABLE QString Inverter::path() const {
    return m_settings.device();
}

Q_INVOKABLE QString Inverter::instance() const {
	return m_settings.instance();
}
