#include <QObject>
#include <QtRemoteObjects/QRemoteObjectHost>
#include "rep_InverterRepositoryRemote_merged.h"
#include "inverterrepository.h"

class InverterRepositoryServer : public InverterRepositoryRemoteSource {
    Q_OBJECT

public:
    explicit InverterRepositoryServer(InverterRepository* repository, QObject* parent = nullptr);
    virtual ~InverterRepositoryServer() = default;

    // Enable remote access
    bool enableRemoting(QRemoteObjectHost* host, const QString& name = "InverterRepositoryRemote");

    // InverterRepositoryRemoteSource interface implementation
    QString path() const override;
    void setPath(QString path) override;
    QString create(const QString& manufacturer, const QString& model, const QString& name) override;
    QString createFromSettings(const QString& settings, const QString& manufacturer, const QString& model) override;
    void remove(const QString& name) override;
    bool exists(const QString& name) override;
    QStringList inverterList() override;
    QStringList names() override;
    QStringList definitions() override;
    QStringList manufacturers() override;
    QStringList models(const QString& manufacturers) override;

    QByteArray getInverterInfo(const QString& name) override;
    QString getInverterReport(const QString& name) override;
    bool connectInverter(const QString& name) override;
    void disconnectInverter(const QString& name) override;
    bool readInverterReport(const QString& name) override;
    bool isInverterConnected(const QString& name) override;
    bool isInverterBusy(const QString& name) override;
    QString getInverterError(const QString& name) override;
    void readInverterById(const QString& name, const QString& uid) override;
    QString execInverterReport(const QString& name) override;

private slots:
    // Forward signals from original repository
    void onInverterCreated(const QString& name, Inverter* inverter);
    void onInverterRemoved(const QString& name);

    // Forward signals from individual inverters
    void onInverterReportReady(const QJsonObject& report);
    void onInverterConnected();
    void onInverterDisconnected();
    void onInverterError(const QString& error);
    void onInverterSensorUpdated(const Sensor& sensorId, const QVariant& value);

private:
    void connectInverterSignals(Inverter* inverter);
    void disconnectInverterSignals(Inverter* inverter);

    InverterRepository* m_repository;
    QSet<Inverter*> m_connectedInverters;
};
