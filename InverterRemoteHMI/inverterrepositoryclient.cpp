#include "InverterRepositoryClient.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>

InverterRepositoryClient::InverterRepositoryClient(QObject* parent)
    : QObject(parent)
    , m_connected(false)
{}

bool InverterRepositoryClient::connectToHost(const QUrl& hostUrl) {
    if (m_node.connectToNode(hostUrl) == false) {
		qWarning() << "Failed to connect to remote object node at" << hostUrl.toString() << " " << m_node.lastError();
		return false;
    }
    m_replica.reset(m_node.acquire<InverterRepositoryRemoteReplica>());

    connect(m_replica.data(), &InverterRepositoryRemoteReplica::stateChanged,
        this, &InverterRepositoryClient::onReplicaStateChanged);
    
    //connect(m_replica.data(), &QRemoteObjectReplica::initialized, this, &InverterRepositoryClient::initialized);

    // Forward signals
    
    connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterCreated,
        this, &InverterRepositoryClient::inverterCreated);
    connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterRemoved,
        this, &InverterRepositoryClient::inverterRemoved);
    connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterReportReady, [this](const QString& name, const QString& report) {
		QJsonObject jsonReport = QJsonDocument::fromJson(report.toUtf8()).object();
		emit inverterReportReady(name, jsonReport);
    });
    //connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterReportReady,
    //    this, &InverterRepositoryClient::inverterReportReady);
    connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterConnected,
        this, &InverterRepositoryClient::inverterConnected);
    connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterDisconnected,
        this, &InverterRepositoryClient::inverterDisconnected);
    connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterError,
        this, &InverterRepositoryClient::inverterError);
    connect(m_replica.data(), &InverterRepositoryRemoteReplica::inverterSensorUpdated,
        this, &InverterRepositoryClient::inverterSensorUpdated);
    
    return true;
}

void InverterRepositoryClient::disconnectFromHost() {
    if (m_replica) {
        m_replica.reset();
    }
    m_connected = false;
    emit disconnected();
}

bool InverterRepositoryClient::isConnected() const {
    return m_connected;
}

void InverterRepositoryClient::onReplicaStateChanged(QRemoteObjectReplica::State state) {
    qDebug() << "InverterRepositoryClient::onReplicaStateChanged" << state;
    bool wasConnected = m_connected;
    m_connected = (state == QRemoteObjectReplica::Valid);

    if (m_connected && !wasConnected) {
        emit connected();
		QTimer::singleShot(0, this, [this]() {
			emit initialized();
		});
    } else if (!m_connected && wasConnected) {
        emit disconnected();
    }
}

// Implement all the forwarding methods
QString InverterRepositoryClient::create(const QString& manufacturer, const QString& model, const QString& name) {
    if (!m_replica || !m_connected) {
        return QString();
    }
    auto ret = m_replica->create(manufacturer, model, name);
    if (ret.waitForFinished() == false) {
        return QString();
    }

    return ret.returnValue();
}

QString InverterRepositoryClient::createFromSettings(const QJsonObject& settings, const QString& manufacturer, const QString& model) {
    if (!m_replica || !m_connected) {
        return QString();
    }
    auto ret = m_replica->createFromSettings(QJsonDocument(settings).toJson(QJsonDocument::Compact), manufacturer, model);
    if (ret.waitForFinished() == false) {
        return QString();
    }

    return ret.returnValue();
}

void InverterRepositoryClient::remove(const QString& name) {
    if (m_replica && m_connected) {
        m_replica->remove(name);
    }
}

bool InverterRepositoryClient::exists(const QString& name) {
    if (!m_replica || !m_connected) {
        return false;
    }
    auto ret = m_replica->exists(name);
    if (ret.waitForFinished() == false) {
        return false;
    }
    return ret.returnValue();
}

QStringList InverterRepositoryClient::inverterList() {
    if (!m_replica || !m_connected) {
        return QStringList();
    }
    auto ret = m_replica->inverterList();
    if (ret.waitForFinished() == false) {
        return QStringList();
    }
    return ret.returnValue();
}

QStringList InverterRepositoryClient::names() {
    if (!m_replica || !m_connected) {
        return QStringList();
    }
    auto ret = m_replica->names();
    if (ret.waitForFinished() == false) {
        return QStringList();
    }

    return ret.returnValue();
}

QStringList InverterRepositoryClient::definitions() {
    if (!m_replica || !m_connected) {
        return QStringList();
    }
    auto ret = m_replica->definitions();
    if (ret.waitForFinished() == false) {
        return QStringList();
    }

    return ret.returnValue();
}

QStringList InverterRepositoryClient::manufacturers() {
    if (!m_replica || !m_connected) {
        return QStringList();
    }
    auto ret = m_replica->manufacturers();
    if (ret.waitForFinished() == false) {
        return QStringList();
    }

    return ret.returnValue();
}

QStringList InverterRepositoryClient::models(const QString& manufacturers) {
    if (!m_replica || !m_connected) {
        return QStringList();
    }
    auto ret = m_replica->models(manufacturers);
    if (ret.waitForFinished() == false) {
        return QStringList();
    }
    
    return ret.returnValue();
}

QString InverterRepositoryClient::path() {
    return m_replica && m_connected ? m_replica->path() : QString();
}

QJsonObject InverterRepositoryClient::getInverterInfo(const QString& name) {
	if (!m_replica || !m_connected) {
		return QJsonObject();
	}
    auto ret = m_replica->getInverterInfo(name);
    if (ret.waitForFinished() == false) {
        return QJsonObject();
    }
    return QJsonDocument::fromJson(ret.returnValue()).object();
}

QJsonObject InverterRepositoryClient::getInverterReport(const QString& name) {
    if (!m_replica || !m_connected) {
        return QJsonObject();
    }
    auto ret = m_replica->getInverterReport(name);
    if (ret.waitForFinished() == false) {
        return QJsonObject();
    }
    return QJsonDocument::fromJson(ret.returnValue().toLocal8Bit()).object();
}

bool InverterRepositoryClient::connectInverter(const QString& name) {
    if (!m_replica || !m_connected) {
        return false;
    }
    auto ret = m_replica->connectInverter(name);
    if (ret.waitForFinished() == false) {
        return false;
    }
    return ret.returnValue();
}

void InverterRepositoryClient::disconnectInverter(const QString& name) {
    if (m_replica && m_connected) {
        m_replica->disconnectInverter(name);
    }
}

bool InverterRepositoryClient::readInverterReport(const QString& name) {
    if (!m_replica || !m_connected) {
        return false;
    }
    auto ret = m_replica->readInverterReport(name);
    if (ret.waitForFinished() == false) {
        return false;
    }

    return ret.returnValue();
}

bool InverterRepositoryClient::isInverterConnected(const QString& name) {
    if (!m_replica || !m_connected) {
        return false;
    }
    auto ret = m_replica->isInverterConnected(name);
    if (ret.waitForFinished() == false) {
        return false;
    }
  
    return ret.returnValue();
}

bool InverterRepositoryClient::isInverterBusy(const QString& name) {
    if (!m_replica || !m_connected) {
        return false;
    }
    auto ret = m_replica->isInverterBusy(name);
    if (ret.waitForFinished() == false) {
        return false;
    }
    return ret.returnValue();
}

QString InverterRepositoryClient::getInverterError(const QString& name) {
	if (!m_replica || !m_connected) {
		return "Not connected";
	}
	auto ret = m_replica->getInverterError(name);
	if (ret.waitForFinished() == false) {
		return "Error retrieving inverter error";
	}
	
    return ret.returnValue();
}

void InverterRepositoryClient::readInverterById(const QString& name, const QString& uid) {
    if (m_replica && m_connected) {
        m_replica->readInverterById(name, uid);
    }
}

QJsonObject InverterRepositoryClient::execInverterReport(const QString& name) {
    if (!m_replica || !m_connected) {
        return QJsonObject();
    }
    auto ret = m_replica->execInverterReport(name);
    if (ret.waitForFinished() == false) {
        return QJsonObject();
    }
    return QJsonDocument::fromJson(ret.returnValue().toLocal8Bit()).object();
}