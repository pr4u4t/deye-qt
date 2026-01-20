#ifndef UDP_DISCOVERYSERVER_H
#define UDP_DISCOVERYSERVER_H

#include "service.h"

#include <QObject>
#include <QUdpSocket>
#include <QNetworkInterface>
#include <QNetworkAddressEntry>
#include <QTimer>
#include <QJsonObject>
#include <QJsonDocument>
#include <QHostAddress>
#include <QMap>
#include <QSet>
#include <QJsonArray>

class UdpDiscoveryServer : public Service {
    Q_OBJECT
	
	static constexpr const int DISCOVERY_PORT = 45454;
	static constexpr const int SERVICE_PORT = 8080;
	static constexpr const char* SERVICE_NAME = "MyQtApplication";
	static constexpr const char* SERVICE_VERSION = "1.0.0";
	static constexpr const int SERVICE_INTERVAL = 5000; // 5 seconds

public:
    UdpDiscoveryServer(QObject* parent = nullptr, int servicePort = -1, int discoveryPort = -1, const QString& name = QString(), const QString& version = QString(), int interval = -1);

    bool start() override;

    void stop() override;

	bool isRunning() const override;

	QString serviceName() const { 
		return m_serviceName; 
	}

	void setServiceName(const QString& name) {
		m_serviceName = name;
	}

	int discoveryPort() const {
		return m_discoveryPort;
	}

	void setDiscoveryPort(int port) {
		m_discoveryPort = port;
	}

	int servicePort() const {
		return m_servicePort;
	}

	void setServicePort(int port) {
		m_servicePort = port;
	}

	QString version() const {
		return m_version;
	}

	void setVersion(const QString& version) {
		m_version = version;
	}

private slots:
	void handleDiscoveryRequest();

	void sendAnnouncements();

private:
	struct NetworkInterface {
		QString name;
		QHostAddress address;
		QHostAddress netmask;
		QString subnet;
		bool isReachable = false;
	};

    struct SocketInfo {
        QUdpSocket* socket;
        NetworkInterface interface;
    };

    void discoverNetworkInterfaces();

    int bindToInterfaces();

    std::optional<QString> calculateSubnet(const QHostAddress& ip, const QHostAddress& netmask);

    int countBits(quint32 mask);

    std::optional<QString> findReceivingInterface(QUdpSocket* socket);

    QString normalizeAddress(const QHostAddress& addr);

    void sendDiscoveryResponse(QUdpSocket* socket, const QHostAddress& clientAddr,
        quint16 clientPort, const QString& interfaceName);

	void sendAnnouncement(const SocketInfo& info);

	int calculateIPv6PrefixLength(const QHostAddress& netmask);

	QJsonObject createPayload(const QString& type, QUdpSocket* socket) const;

	QString m_serviceName;
	quint16 m_servicePort;
	quint16 m_discoveryPort;
	QList<NetworkInterface> m_interfaces;
	QList<SocketInfo> m_sockets;
	QTimer* m_announceTimer = nullptr;
	QString m_version;
	int m_interval;
};

/*

class UdpDiscoveryServer : public Service {
    Q_OBJECT

    static constexpr const int DISCOVERY_PORT = 45454;
    static constexpr const int SERVICE_PORT = 8080;
    static constexpr const char* SERVICE_NAME = "MyQtApplication";
	static constexpr const char* SERVICE_VERSION = "1.0.0";
	static constexpr const int SERVICE_INTERVAL = 5000; // 5 seconds
public:
    explicit UdpDiscoveryServer(QObject* parent = nullptr, int servicePort = -1, int discoveryPort = -1, const QString& name = QString(), const QString& version = QString(), int interval = -1);

	bool start() override;

	void stop() override;

	bool isRunning() const override;

	void setDiscoveryPort(int port) {
		m_discovoryPort = port;
	}

	void setServicePort(int port) {
		m_servicePort = port;
	}

	void setServiceName(const QString& name) {
		m_serviceName = name;
	}

	void setVersion(const QString& version) {
		m_version = version;
	}

	void setInterval(int interval) {
		m_interval = interval;
	}

	~UdpDiscoveryServer() override {
		if (m_socket) {
			m_socket->close();
			delete m_socket;
		}
		if (m_announceTimer) {
			m_announceTimer->stop();
			delete m_announceTimer;
		}
	}
	
	int discoveryPort() const { return m_discovoryPort; }

	int servicePort() const { return m_servicePort; }

	QString serviceName() const { return m_serviceName; }
	
	QString version() const { return m_version; }

	int interval() const { return m_interval; }

private slots:
    void handleDiscoveryRequest();

    void sendAnnouncement();

private:
	void setup();

    void sendResponse(const QHostAddress& target, quint16 port);

    QStringList getLocalIP() const;

	QString getBestLocalIpForSender(const QHostAddress& senderAddress) const;

    QUdpSocket* m_socket = nullptr;
    QTimer* m_announceTimer = nullptr;
	int m_discovoryPort;
	int m_servicePort;
	QString m_serviceName;
    QString m_version;
	int m_interval;
};
*/

#endif // UDP_DISCOVERYSERVER_H