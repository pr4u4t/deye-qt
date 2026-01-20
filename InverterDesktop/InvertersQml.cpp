#include "InvertersQml.h"
#include <QQmlEngine>

InvertersQml::InvertersQml(const QString& path)
	: InverterRepository(path){}

InvertersQml::~InvertersQml(){}

Inverter* InvertersQml::create(const QString& manufacturer, const QString& model, const QString& name) {
	auto ret = InverterRepository::create(manufacturer, model, name);
	QQmlEngine::setObjectOwnership(ret, QQmlEngine::CppOwnership);
	return ret;
}

Inverter* InvertersQml::create(const QJsonObject& settings, const QString& manufacturer, const QString& model) {
	auto ret = InverterRepository::create(settings, manufacturer, model);
	QQmlEngine::setObjectOwnership(ret, QQmlEngine::CppOwnership);
	return ret;
}
