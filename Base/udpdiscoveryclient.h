#ifndef UDPDISCOVERYCLIENT_H
#define UDPDISCOVERYCLIENT_H

#include <QObject>
#include <QUdpSocket>
#include <QTimer>
#include <QNetworkInterface>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QDebug>

#include "service.h"

// Service information structure
struct ServiceInfo {
    QString name;
    QString host;
    int port;
    QString version;
    QString interface;
    QString subnet;
    QString protocol;  // "IPv4" or "IPv6"
    qint64 lastSeen;
};

class UdpDiscoveryClient : public Service {
    Q_OBJECT

    static constexpr const int DISCOVERY_PORT = 45454;
    static constexpr const char* SERVICE_NAME = "MyQtApplication";
    static constexpr const int SCAN_INTERVAL = 5000; // 5 seconds
    static constexpr const int CLEANUP_INTERVAL = 5000;

public:
    explicit UdpDiscoveryClient(QObject* parent = nullptr,
        int discoveryPort = -1,
        const QString& serviceName = QString(),
        int discoveryInterval = -1,
        int cleanupInterval = -1);

    ~UdpDiscoveryClient();

    bool start();
    void stop();
    bool isRunning() const;

    QList<ServiceInfo> getDiscoveredServices() const;

    // Getters
    int discoveryPort() const { return m_discoveryPort; }
    int interval() const { return m_interval; }
    int cleanupInterval() const { return m_cleanupInterval; }
    QString serviceName() const { return m_serviceName; }

signals:
    void serviceDiscovered(const ServiceInfo& service);
    void serviceUpdated(const ServiceInfo& service);
    void serviceRemoved(const QString& serviceId);

private slots:
    void handleIncomingData();
    void sendDiscoveryRequest();
    void cleanupStaleServices();

private:
    // Network interface structure
    struct NetworkInterface {
        QString name;
        QHostAddress address;
        QHostAddress netmask;
        QString subnet;
    };

    // Socket information structure  
    struct SocketInfo {
        QUdpSocket* socket;
        NetworkInterface interface;
    };

    void setup();
    void discoverNetworkInterfaces();
    bool bindToInterfaces();
    void processServiceMessage(const QJsonObject& message,
        const QHostAddress& sender,
        quint16 senderPort,
        const QString& receivingInterface);
    QString normalizeAddress(const QHostAddress& addr);

    // Network interface management
    QList<NetworkInterface> m_interfaces;
    QList<SocketInfo> m_sockets;

    // Timers
    QTimer* m_scanTimer;
    QTimer* m_cleanupTimer;

    // Configuration
    int m_discoveryPort;
    int m_interval;
    int m_cleanupInterval;
    QString m_serviceName;

    // Discovered services
    QHash<QString, ServiceInfo> m_services; // serviceId -> ServiceInfo
};

#endif // UDPDISCOVERYCLIENT_H