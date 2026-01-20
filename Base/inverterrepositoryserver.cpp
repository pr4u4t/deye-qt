#include "inverterrepositoryserver.h"
#include "inverter.h"
#include <QJsonDocument>
#include <QJsonObject>

InverterRepositoryServer::InverterRepositoryServer(InverterRepository* repository, QObject* parent)
    : InverterRepositoryRemoteSource(parent)
    , m_repository(repository)
{
    // Connect to repository signals
    connect(m_repository, &InverterRepository::inverterCreated,
        this, &InverterRepositoryServer::onInverterCreated);
    connect(m_repository, &InverterRepository::inverterRemoved,
        this, &InverterRepositoryServer::onInverterRemoved);

	// Connect to individual inverter signals
    const auto names = m_repository->names();
    for (const auto& name : names) {
		Inverter* inverter = m_repository->find(name);
		if (inverter != nullptr) {
			connectInverterSignals(inverter);
		}
    }
}

bool InverterRepositoryServer::enableRemoting(QRemoteObjectHost* host, const QString& name) {
    return host->enableRemoting(this, name);
}

QString InverterRepositoryServer::path() const {
    return m_repository->path();
}

void  InverterRepositoryServer::setPath(QString path) { 
    Q_UNUSED(path); 
}

QString InverterRepositoryServer::create(const QString& manufacturer, const QString& model, const QString& name) {
    Inverter* inverter = m_repository->create(manufacturer, model, name);
    return inverter ? inverter->instance() : QString();
}

QString InverterRepositoryServer::createFromSettings(const QString& settings, const QString& manufacturer, const QString& model) {
	const auto jsonSettings = QJsonDocument::fromJson(settings.toUtf8()).object();
    Inverter* inverter = m_repository->create(jsonSettings, manufacturer, model);
    return inverter ? inverter->instance() : QString();
}

void InverterRepositoryServer::remove(const QString& name) {
    m_repository->remove(name);
}

bool InverterRepositoryServer::exists(const QString& name) {
    return m_repository->find(name) != nullptr;
}

QStringList InverterRepositoryServer::inverterList() {
    auto ret = m_repository->inverterList();
    qDebug() << ret;
    return m_repository->inverterList();
}

QStringList InverterRepositoryServer::names() {
    return m_repository->names();
}

QStringList InverterRepositoryServer::definitions() {
    return m_repository->definitions();
}

QStringList InverterRepositoryServer::manufacturers() {
    return m_repository->manufacturers();
}

QStringList InverterRepositoryServer::models(const QString& manufacturers) {
    return m_repository->models(manufacturers);
}

QByteArray InverterRepositoryServer::getInverterInfo(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    if (!inverter) {
        return QByteArray();
    }

    QJsonObject info;
    info["manufacturer"] = inverter->manufacturer();
    info["model"] = inverter->model();
    info["path"] = inverter->path();
    info["instance"] = inverter->instance();
    info["uuid"] = inverter->uuid();
    info["connected"] = inverter->isConnected();
    info["busy"] = inverter->isBusy();
    return QJsonDocument(info).toJson(QJsonDocument::Compact);
}

QString InverterRepositoryServer::getInverterReport(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    return inverter ? QJsonDocument(inverter->report()).toJson(QJsonDocument::Compact) : QString();
}

bool InverterRepositoryServer::connectInverter(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    return inverter ? inverter->connectDevice() : false;
}

void InverterRepositoryServer::disconnectInverter(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    if (inverter) {
        inverter->disconnectDevice();
    }
}

bool InverterRepositoryServer::readInverterReport(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    return inverter ? inverter->readReport() : false;
}

bool InverterRepositoryServer::isInverterConnected(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    return inverter ? inverter->isConnected() : false;
}

bool InverterRepositoryServer::isInverterBusy(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    return inverter ? inverter->isBusy() : false;
}

QString InverterRepositoryServer::getInverterError(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    return inverter ? inverter->errorString() : "Inverter not found";
}

void InverterRepositoryServer::readInverterById(const QString& name, const QString& uid) {
    Inverter* inverter = m_repository->find(name);
    if (inverter) {
        inverter->readById(uid);
    }
}

QString InverterRepositoryServer::execInverterReport(const QString& name) {
    Inverter* inverter = m_repository->find(name);
    return inverter ? QJsonDocument(inverter->execReport()).toJson(QJsonDocument::Compact) : QString();
}

void InverterRepositoryServer::onInverterCreated(const QString& name, Inverter* inverter) {
    if (inverter) {
        connectInverterSignals(inverter);
    }
    emit inverterCreated(name);
}

void InverterRepositoryServer::onInverterRemoved(const QString& name) {
    emit inverterRemoved(name);
}

void InverterRepositoryServer::onInverterReportReady(const QJsonObject& report) {
    Inverter* inverter = qobject_cast<Inverter*>(sender());
    if (inverter) {
        emit inverterReportReady(inverter->instance(), QJsonDocument(report).toJson(QJsonDocument::Compact));
    }
}

void InverterRepositoryServer::onInverterConnected() {
    Inverter* inverter = qobject_cast<Inverter*>(sender());
    if (inverter) {
        emit inverterConnected(inverter->instance());
    }
}

void InverterRepositoryServer::onInverterDisconnected() {
    Inverter* inverter = qobject_cast<Inverter*>(sender());
    if (inverter) {
        emit inverterDisconnected(inverter->instance());
    }
}

void InverterRepositoryServer::onInverterError(const QString& error) {
    Inverter* inverter = qobject_cast<Inverter*>(sender());
    if (inverter) {
        emit inverterError(inverter->instance(), error);
    }
}

void InverterRepositoryServer::onInverterSensorUpdated(const Sensor& sensor, const QVariant& value) {
    Inverter* inverter = qobject_cast<Inverter*>(sender());
    if (inverter) {
        emit inverterSensorUpdated(inverter->instance(), sensor.uniqueId(), value.toString());
    }
}

void InverterRepositoryServer::connectInverterSignals(Inverter* inverter) {
    if (!inverter || m_connectedInverters.contains(inverter)) {
        return;
    }

    connect(inverter, &Inverter::reportReady, this, &InverterRepositoryServer::onInverterReportReady);
    connect(inverter, &Inverter::connected, this, &InverterRepositoryServer::onInverterConnected);
    connect(inverter, &Inverter::disconnected, this, &InverterRepositoryServer::onInverterDisconnected);
    connect(inverter, &Inverter::error, this, &InverterRepositoryServer::onInverterError);
    connect(inverter, &Inverter::sensorUpdated, this, &InverterRepositoryServer::onInverterSensorUpdated);

    m_connectedInverters.insert(inverter);
}

void InverterRepositoryServer::disconnectInverterSignals(Inverter* inverter) {
    if (!inverter || !m_connectedInverters.contains(inverter)) {
        return;
    }

    disconnect(inverter, nullptr, this, nullptr);
    m_connectedInverters.remove(inverter);
}
