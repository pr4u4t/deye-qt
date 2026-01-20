#ifndef INVERTERREPOSITORYCLIENT_H
#define INVERTERREPOSITORYCLIENT_H

#include <QObject>
#include <QSharedPointer>
#include <QtRemoteObjects/QRemoteObjectNode>
#include "rep_InverterRepositoryRemote_merged.h"
#include <QJsonObject>
#include <QJsonDocument>

class InverterRepositoryClient : public QObject {
    Q_OBJECT

public:
    explicit InverterRepositoryClient(QObject* parent = nullptr);
    virtual ~InverterRepositoryClient() = default;

    // Connection management
    bool connectToHost(const QUrl& hostUrl);
    void disconnectFromHost();
    bool isConnected() const;

    // Status check
    Q_INVOKABLE bool isInitialized() const {
		return m_connected && m_replica && m_replica->isInitialized();
    }

    // Repository operations
    Q_INVOKABLE QString create(const QString& manufacturer, const QString& model, const QString& name);
    Q_INVOKABLE QString createFromSettings(const QJsonObject& settings, const QString& manufacturer, const QString& model);
    Q_INVOKABLE void remove(const QString& name);
    Q_INVOKABLE bool exists(const QString& name);
    Q_INVOKABLE QStringList inverterList();
    Q_INVOKABLE QStringList names();
    Q_INVOKABLE QStringList definitions();
    Q_INVOKABLE QStringList manufacturers();
    Q_INVOKABLE QStringList models(const QString& manufacturers);
    Q_INVOKABLE QString path();

    // Inverter operations
    Q_INVOKABLE QJsonObject getInverterInfo(const QString& name);
    Q_INVOKABLE QJsonObject getInverterReport(const QString& name);
    Q_INVOKABLE bool connectInverter(const QString& name);
    Q_INVOKABLE void disconnectInverter(const QString& name);
    Q_INVOKABLE bool readInverterReport(const QString& name);
    Q_INVOKABLE bool isInverterConnected(const QString& name);
    Q_INVOKABLE bool isInverterBusy(const QString& name);
    Q_INVOKABLE QString getInverterError(const QString& name);
    Q_INVOKABLE void readInverterById(const QString& name, const QString& uid);
    Q_INVOKABLE QJsonObject execInverterReport(const QString& name);

signals:
    void connected();
    void disconnected();
    void inverterCreated(const QString& name);
    void inverterRemoved(const QString& name);
    void inverterReportReady(const QString& name, const QJsonObject& report);
    void inverterConnected(const QString& name);
    void inverterDisconnected(const QString& name);
    void inverterError(const QString& name, const QString& error);
    void inverterSensorUpdated(const QString& name, const QString& sensorId, const QVariant& value);
    void initialized();

private slots:
    void onReplicaStateChanged(QRemoteObjectReplica::State state);

private:
    QRemoteObjectNode m_node;
    QSharedPointer<InverterRepositoryRemoteReplica> m_replica;
    bool m_connected;
};

#endif
