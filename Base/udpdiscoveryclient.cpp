#include "udpdiscoveryclient.h"

UdpDiscoveryClient::UdpDiscoveryClient(QObject* parent, int discoveryPort, const QString& serviceName, int discoveryInterval, int cleanupInterval)
    : Service("UdpDiscoveryClient", parent)
    , m_scanTimer(new QTimer(this))
    , m_cleanupTimer(new QTimer(this))
    , m_discoveryPort((discoveryPort > -1) ? discoveryPort : DISCOVERY_PORT)
    , m_interval((discoveryInterval > -1) ? discoveryInterval : SCAN_INTERVAL)
    , m_cleanupInterval((cleanupInterval > -1) ? cleanupInterval : CLEANUP_INTERVAL)
    , m_serviceName((serviceName.isEmpty() == false) ? serviceName : SERVICE_NAME) {
    setup();
}

UdpDiscoveryClient::~UdpDiscoveryClient() {
    stop();
}

void UdpDiscoveryClient::setup() {
    // Set up periodic scanning
    connect(m_scanTimer, &QTimer::timeout, this, &UdpDiscoveryClient::sendDiscoveryRequest);

    // Set up cleanup timer to remove stale services
    connect(m_cleanupTimer, &QTimer::timeout, this, &UdpDiscoveryClient::cleanupStaleServices);
}

bool UdpDiscoveryClient::start() {
    if (m_cleanupTimer == nullptr) {
        qWarning() << "Cleanup timer is not initialized!";
        return false;
    }

    if (m_scanTimer == nullptr) {
        qWarning() << "Scan timer is not initialized!";
        return false;
    }

    // Discover and bind to network interfaces
    discoverNetworkInterfaces();
    if (!bindToInterfaces()) {
        qWarning() << "Failed to bind to any network interfaces";
        return false;
    }

    m_scanTimer->start(interval());
    m_cleanupTimer->start(cleanupInterval());
    qDebug() << "Discovery client started on" << m_sockets.size() << "interfaces";
    return true;
}

void UdpDiscoveryClient::stop() {
    // Stop timers
    if (m_scanTimer != nullptr) {
        m_scanTimer->stop();
        qDebug() << "Scan timer stopped";
    } else {
        qDebug() << "Scan timer is not initialized!";
    }

    if (m_cleanupTimer != nullptr) {
        m_cleanupTimer->stop();
        qDebug() << "Cleanup timer stopped";
    } else {
        qDebug() << "Cleanup timer is not initialized!";
    }

    // Close all sockets
    for (auto& socketInfo : m_sockets) {
        if (socketInfo.socket) {
            socketInfo.socket->close();
            socketInfo.socket->deleteLater();
        }
    }
    m_sockets.clear();

    qDebug() << "Discovery client stopped";
}

bool UdpDiscoveryClient::isRunning() const {
    if (m_scanTimer == nullptr || m_cleanupTimer == nullptr) {
        return false;
    }

    if (!m_scanTimer->isActive() || !m_cleanupTimer->isActive()) {
        return false;
    }

    if (m_sockets.isEmpty()) {
        return false;
    }

    // Check if at least one socket is bound
    for (const SocketInfo& info : m_sockets) {
        if (info.socket && info.socket->state() == QAbstractSocket::BoundState) {
            return true;
        }
    }

    return false;
}

QList<ServiceInfo> UdpDiscoveryClient::getDiscoveredServices() const {
    return m_services.values();
}

void UdpDiscoveryClient::discoverNetworkInterfaces() {
    m_interfaces.clear();

    QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface& iface : interfaces) {
        // Skip inactive, loopback, or virtual interfaces
        if (!(iface.flags() & QNetworkInterface::IsUp) ||
            !(iface.flags() & QNetworkInterface::IsRunning) ||
            (iface.flags() & QNetworkInterface::IsLoopBack)) {
            continue;
        }

        QList<QNetworkAddressEntry> entries = iface.addressEntries();
        for (const QNetworkAddressEntry& entry : entries) {
            QHostAddress addr = entry.ip();

            // Handle both IPv4 and IPv6
            if (addr.protocol() != QAbstractSocket::IPv4Protocol &&
                addr.protocol() != QAbstractSocket::IPv6Protocol) {
                continue;
            }

            // Skip IPv6 link-local addresses unless specifically needed
            if (addr.protocol() == QAbstractSocket::IPv6Protocol && addr.isLinkLocal()) {
                continue;
            }

            NetworkInterface netIface;
            netIface.name = iface.name();
            netIface.address = addr;
            netIface.netmask = entry.netmask();

            m_interfaces.append(netIface);
            qDebug() << "Found interface:" << netIface.name
                << "IP:" << netIface.address.toString()
                << "Protocol:" << (addr.protocol() == QAbstractSocket::IPv4Protocol ? "IPv4" : "IPv6");
        }
    }
}

bool UdpDiscoveryClient::bindToInterfaces() {
    bool success = false;

    for (const NetworkInterface& iface : m_interfaces) {
        QUdpSocket* socket = new QUdpSocket(this);

        // Try to bind to specific interface
        if (socket->bind(iface.address, m_discoveryPort, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)) {
            SocketInfo socketInfo;
            socketInfo.socket = socket;
            socketInfo.interface = iface;
            m_sockets.append(socketInfo);

            // Connect to handle incoming data for this socket
            connect(socket, &QUdpSocket::readyRead, this, &UdpDiscoveryClient::handleIncomingData);

            QString protocol = (iface.address.protocol() == QAbstractSocket::IPv4Protocol) ? "IPv4" : "IPv6";
            qDebug() << "Bound to interface:" << iface.name
                << "(" << iface.address.toString() << ":" << m_discoveryPort << ")"
                << "Protocol:" << protocol;
            success = true;
        } else {
            qWarning() << "Failed to bind to interface:" << iface.name
                << "(" << iface.address.toString() << ")"
                << "Error:" << socket->errorString();
            delete socket;
        }
    }

    return success;
}

void UdpDiscoveryClient::handleIncomingData() {
    QUdpSocket* socket = qobject_cast<QUdpSocket*>(sender());
    if (!socket) {
        return;
    }

    // Find which interface received this data
    QString receivingInterface;
    for (const SocketInfo& info : m_sockets) {
        if (info.socket == socket) {
            receivingInterface = info.interface.name;
            break;
        }
    }

    while (socket->hasPendingDatagrams()) {
        QByteArray data;
        data.resize(static_cast<int>(socket->pendingDatagramSize()));
        QHostAddress sender;
        quint16 senderPort;

        socket->readDatagram(data.data(), data.size(), &sender, &senderPort);

        qDebug() << "Received data on interface:" << receivingInterface
            << "from:" << normalizeAddress(sender) << ":" << senderPort;

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isNull()) {
            qWarning() << "Invalid JSON received from" << sender.toString();
            continue;
        }

        QJsonObject message = doc.object();
        processServiceMessage(message, sender, senderPort, receivingInterface);
    }
}

void UdpDiscoveryClient::processServiceMessage(const QJsonObject& message, const QHostAddress& sender,
    quint16 senderPort, const QString& receivingInterface) {
    QString type = message["type"].toString();
    QString service = message["name"].toString();

    if (service != serviceName()) {
        return; // Not our service
    }

    if (type != "discovery_response" && type != "service_announcement") {
        return; // Not a service message we care about
    }

    ServiceInfo info;

    info.name = message["name"].toString();
    info.host = message["host"].toString();
    info.port = message["port"].toInt();
    info.version = message["version"].toString();
    info.interface = receivingInterface;
    
    // Use sender address if host is not specified or is empty
    if (info.host.isEmpty()) {
        info.host = normalizeAddress(sender);
    }

    info.lastSeen = QDateTime::currentSecsSinceEpoch();
    info.protocol = (sender.protocol() == QAbstractSocket::IPv4Protocol) ? "IPv4" : "IPv6";

    QString serviceId = QString("%1:%2").arg(info.host).arg(info.port);

    bool isNew = !m_services.contains(serviceId);
    m_services[serviceId] = info;

    if (isNew) {
        qDebug() << "Discovered service:" << serviceId << info.name
            << "via" << info.protocol << "on" << receivingInterface;
        emit serviceDiscovered(info);
    } else {
        qDebug() << "Updated service:" << serviceId << "on" << receivingInterface;
        emit serviceUpdated(info);
    }
}

void UdpDiscoveryClient::sendDiscoveryRequest() {
    QJsonObject request;
    request["type"] = "discovery_request";
    request["service"] = serviceName();
    request["timestamp"] = QDateTime::currentSecsSinceEpoch();

    QJsonDocument doc(request);
    QByteArray data = doc.toJson(QJsonDocument::Compact);

    int sentCount = 0;

    // Send discovery requests from all interfaces
    for (const SocketInfo& info : m_sockets) {
        if (!info.socket || info.socket->state() != QAbstractSocket::BoundState) {
            continue;
        }

        bool sent = false;

        if (info.interface.address.protocol() == QAbstractSocket::IPv4Protocol) {
            // IPv4 broadcast
            qint64 result = info.socket->writeDatagram(data, QHostAddress::Broadcast, m_discoveryPort);
            sent = (result != -1);

            if (sent) {
                qDebug() << "Sent IPv4 discovery request from" << info.interface.address.toString()
                    << "on" << info.interface.name;
            } else {
                qWarning() << "Failed to send IPv4 discovery request from" << info.interface.name
                    << "Error:" << info.socket->errorString();
            }
        } else if (info.interface.address.protocol() == QAbstractSocket::IPv6Protocol) {
            // IPv6 multicast - try multiple multicast addresses
            QList<QHostAddress> multicastAddresses = {
                QHostAddress("ff02::1"),    // Link-local all nodes
                QHostAddress("ff05::1")     // Site-local all nodes (if needed)
            };

            for (const QHostAddress& multicastAddr : multicastAddresses) {
                qint64 result = info.socket->writeDatagram(data, multicastAddr, m_discoveryPort);
                if (result != -1) {
                    sent = true;
                    qDebug() << "Sent IPv6 discovery request from" << info.interface.address.toString()
                        << "to" << multicastAddr.toString() << "on" << info.interface.name;
                    break; // Success with first multicast address
                }
            }

            if (!sent) {
                qWarning() << "Failed to send IPv6 discovery request from" << info.interface.name
                    << "Error:" << info.socket->errorString();
            }
        }

        if (sent) {
            sentCount++;
        }
    }

    if (sentCount > 0) {
        qDebug() << "Sent discovery requests from" << sentCount << "interfaces";
    } else {
        qWarning() << "Failed to send discovery requests from any interface";
    }
}

void UdpDiscoveryClient::cleanupStaleServices() {
    qint64 currentTime = QDateTime::currentSecsSinceEpoch();
    QStringList toRemove;

    for (auto it = m_services.begin(); it != m_services.end(); ++it) {
        if (currentTime - it.value().lastSeen > 30) { // 30 seconds timeout
            toRemove.append(it.key());
        }
    }

    for (const QString& serviceId : toRemove) {
        ServiceInfo removedService = m_services.value(serviceId);
        qDebug() << "Removing stale service:" << serviceId
            << "last seen" << (currentTime - removedService.lastSeen) << "seconds ago";
        m_services.remove(serviceId);
        emit serviceRemoved(serviceId);
    }
}

QString UdpDiscoveryClient::normalizeAddress(const QHostAddress& addr) {
    if (addr.protocol() == QAbstractSocket::IPv6Protocol) {
        // Handle IPv4-mapped IPv6 addresses
        if (addr.toString().startsWith("::ffff:")) {
            return addr.toString().mid(7);
        }
        // For regular IPv6, remove zone ID if present
        QString addrStr = addr.toString();
        int zoneIndex = addrStr.indexOf('%');
        if (zoneIndex != -1) {
            return addrStr.left(zoneIndex);
        }
    }
    return addr.toString();
}