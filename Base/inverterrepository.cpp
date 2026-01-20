#include "inverterrepository.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>
#include <QDir>

#include "dummy.h"
#include "modbusinverter.h"

InverterRepository* InverterRepository::m_instance = nullptr;
QMap<QString, InverterLoader*> InverterRepository::m_loaders = QMap<QString, InverterLoader*>({
	{ "dummy", new InverterLoaderTpl<Dummy>() },
	{ "modbus", new InverterLoaderTpl<ModbusInverter>()}
});
QMap<QString, Inverter*> InverterRepository::m_instances = QMap<QString, Inverter*>();

Inverter* InverterRepository::create(const QString& manufacturer, const QString& model, const QString& name) {

	if (name.isEmpty() == true) {
		qDebug() << "Inverter name is empty.";
		return nullptr;
	}

	if (m_instances.contains(name) == true) {
		qDebug() << "Inverter with name" << name << "already exists.";
		return nullptr;
	}

	const auto def = find(manufacturer, model);

	if (def.has_value() == false) {
		return nullptr;
	}

	const auto spec = def.value();
	if (m_loaders.contains(spec["type"].toString()) == false) {
		qDebug() << "Inverter type not found:" << spec["type"].toString();
		return nullptr;
	}

	auto ret = m_loaders[spec["type"].toString()]->create(InverterSettings(), spec);
	if (ret == nullptr) {
		qDebug() << "Failed to create inverter:" << spec["type"].toString();
		return nullptr;
	}

	m_instances[name] = ret;

	emit inverterCreated(name, ret);

	return ret;
}

Inverter* InverterRepository::create(const InverterSettings& settings, const QString& manufacturer, const QString& model) {
	if (settings.instance().isEmpty() == true) {
		qDebug() << "Inverter name is empty.";
		return nullptr;
	}

	if (m_instances.contains(settings.instance()) == true) {
		qDebug() << "Inverter with name" << settings.instance() << "already exists.";
		return nullptr;
	}
	
	const auto def = find(manufacturer, model);

	if (def.has_value() == false) {
		return nullptr;
	}

	const auto spec = def.value();
	if (m_loaders.contains(spec["type"].toString()) == false) {
		qDebug() << "Inverter type not found:" << spec["type"].toString();
		return nullptr;
	}

	auto ret = m_loaders[spec["type"].toString()]->create(settings, spec);
	if (ret == nullptr) {
		qDebug() << "Failed to create inverter:" << spec["type"].toString();
		return nullptr;
	}

	m_instances[settings.instance()] = ret;

	emit inverterCreated(settings.instance(), ret);

	return ret;
}

std::optional<const QJsonObject> InverterRepository::find(const QString& manufacturer, const QString& model) const {
	qDebug() << "InverterRepository::find(const QString& manufacturer, const QString& model)";
	
	if (m_path.isEmpty()) {
		qWarning() << "Path is empty.";
		return std::nullopt;
	}

	QString filePath = m_path + "/" + manufacturer.toLower().replace(" ", "_") + "_" + model.toLower().replace(" ", "_") + ".json";
	
	QFile file(filePath);
	if (!file.open(QIODevice::ReadOnly)) {
		qWarning() << "Failed to open file:" << m_path;
		return std::nullopt;
	}
	// Read the file content
	const auto contents = file.readAll();
	QJsonDocument doc = QJsonDocument::fromJson(contents);
	file.close();
	if (doc.isObject() == false) {
		qWarning() << "Invalid JSON format in file.";
		return std::nullopt;
	}
	
	const QJsonObject o = doc.object();
	if (o.isEmpty()) {
		qWarning() << "Empty JSON object.";
		return std::nullopt;
	}

	if (o.contains("manufacturer") == false || o.contains("model") == false) {
		qWarning() << "Invalid JSON object: missing manufacturer or model.";
		return std::nullopt;
	}

	if (o["manufacturer"].toString().toLower() != manufacturer.toLower()) {
		qWarning() << "Manufacturer mismatch: expected" << manufacturer << "but got" << o["manufacturer"].toString();
		return std::nullopt;
	}

	if (o["model"].toString().toLower() != model.toLower()) {
		qWarning() << "Model mismatch: expected" << model << "but got" << o["model"].toString();
		return std::nullopt;
	}

	if (o.contains("map") == false) {
		qWarning() << "Invalid JSON object: missing map.";
		return std::nullopt;
	}

	if (o["map"].isArray() == false) {
		qWarning() << "Invalid JSON object: map is not an array.";
		return std::nullopt;
	}

	if (o.contains("type") == false) {
		qWarning() << "Invalid JSON object: missing type.";
		return std::nullopt;
	}

	return o;
}

QStringList InverterRepository::definitions() const {
	QDir dir(m_path);

	return dir.entryList(QStringList() << "*.json", QDir::Files | QDir::NoSymLinks);
}

QStringList InverterRepository::inverterList() const {
	QStringList list;
	QDir dir(m_path);
	QStringList filters;
	filters << "*.json";
	dir.setNameFilters(filters);
	dir.setFilter(QDir::Files | QDir::NoSymLinks);
	for (const QString& file : dir.entryList()) {
		list.append(file);
	}
	return list;
}

Inverter* InverterRepository::find(const QString& name) const {
	if (m_instances.contains(name) == false) {
		return nullptr;
	}

	return m_instances[name];
}

QList<Inverter*> InverterRepository::inverters() const {
	QList<Inverter*> ret;
	for (auto it = m_instances.begin(); it != m_instances.end(); ++it) {
		ret.append(it.value());
	}
	return ret;
}

Q_INVOKABLE QStringList InverterRepository::names() const {
	QStringList ret;
	for (auto it = m_instances.begin(); it != m_instances.end(); ++it) {
		ret.append(it.key());
	}
	return ret;
}

Inverter* InverterRepository::create(const QJsonObject& settings, const QString& manufacturer, const QString& model) {
	if (settings.isEmpty() == true) {
		qDebug() << "Inverter settings is empty.";
		return nullptr;
	}

	if (settings.contains("instance") == false) {
		qDebug() << "Inverter settings does not contain instance.";
		return nullptr;
	}

	return create(InverterSettings(settings), manufacturer, model);
}

Q_INVOKABLE void InverterRepository::remove(const QString& name) {
	if (m_instances.contains(name) == false) {
		qDebug() << "Inverter with name" << name << "does not exist.";
		return;
	}
	auto inv = m_instances[name];
	m_instances.remove(name);
	inv->deleteLater();
	emit inverterRemoved(name);
}

QJsonObject InverterRepository::state() const {
	QJsonObject ret;

	for (auto it = m_instances.begin(); it != m_instances.end(); ++it) {
		const auto inverter = it.value();
		if (inverter == nullptr) {
			continue;
		}
		ret[inverter->instance()] = inverter->settings().toJsonObject();
	}

	return ret;
}

int InverterRepository::restoreState(const QJsonObject& state) {
	int ret = 0;
	
	if (state.isEmpty() == true) {
		qDebug() << "State is empty.";
		return 0;
	}

	for (const auto o : state) {
		if (o.isObject() == false) {
			qDebug() << "State is not an object.";
			continue;
		}
		const auto obj = o.toObject();
		if (obj.contains("instance") == false) {
			qDebug() << "State does not contain instance.";
			continue;
		}
		const auto name = obj["instance"].toString();
		if (m_instances.contains(name) == true) {
			qDebug() << "Inverter with name" << name << "already exists.";
			continue;
		}
		if (obj.contains("manufacturer") == false || obj.contains("model") == false) {
			qDebug() << "State does not contain manufacturer or model.";
			continue;
		}
		auto inv = create(obj, obj["manufacturer"].toString(), obj["model"].toString());
		if (inv == nullptr) {
			qDebug() << "Failed to create inverter:" << name;
			continue;
		}

		++ret;
	}

	return ret;
}

QStringList InverterRepository::manufacturers() const {
	QStringList ret;
	QDir dir(m_path);
	QStringList filters;
	filters << "*.json";
	dir.setNameFilters(filters);
	dir.setFilter(QDir::Files | QDir::NoSymLinks);
	for (const QString& file : dir.entryList()) {
		const auto name = file.split("_");
		if (name.size() < 2) {
			continue;
		}
		ret.append(name[0]);
	}
	return ret;
}

QStringList InverterRepository::models(const QString& manufacturer) const {
	QStringList ret;

	if (manufacturers().contains(manufacturer) == false) {
		qDebug() << "Manufacturer" << manufacturer << "not found.";
		return ret;
	}

	QDir dir(m_path);
	QStringList filters;
	filters << manufacturer.toLower().replace(" ", "_") + "_*.json";
	dir.setNameFilters(filters);
	dir.setFilter(QDir::Files | QDir::NoSymLinks);
	for (const QString& file : dir.entryList()) {
		const auto name = file.split("_");
		if (name.size() < 2) {
			continue;
		}
		const auto tmp = name[1].split('.');
		if (tmp.size() < 2) {
			continue;
		}

		ret.append(tmp[0]);
	}

	return ret;
}