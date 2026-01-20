#include "udpdiscoveryserver.h"

UdpDiscoveryServer::UdpDiscoveryServer(QObject* parent, int servicePort, int discoveryPort, const QString& name, const QString& version, int interval)
	: Service("UdpDiscoveryServer", parent)
	, m_announceTimer(new QTimer(this))
	, m_discoveryPort((discoveryPort > 0) ? discoveryPort : DISCOVERY_PORT)
	, m_servicePort((servicePort > 0) ? servicePort : SERVICE_PORT)
	, m_serviceName((name.isEmpty() == false) ? name : SERVICE_NAME)
	, m_version((version.isEmpty() == false) ? version : SERVICE_NAME)
	, m_interval((interval > 0) ? interval : SERVICE_INTERVAL) {
	connect(m_announceTimer, &QTimer::timeout, this, &UdpDiscoveryServer::sendAnnouncements);
}

bool UdpDiscoveryServer::start() {
	discoverNetworkInterfaces();
	if (bindToInterfaces() == 0) {
		return false;
	}

	m_announceTimer->setInterval(m_interval);
	m_announceTimer->start();
	return true;
}

void UdpDiscoveryServer::stop() {
	for (auto& socketInfo : m_sockets) {
		socketInfo.socket->close();
		socketInfo.socket->deleteLater();
	}

	m_sockets.clear();
}

bool UdpDiscoveryServer::isRunning() const {
	if (m_announceTimer == nullptr) {
		qWarning() << "Announcement timer is not initialized!";
		return false;
	}

	if (!m_announceTimer->isActive()) {
		return false;
	}

	if (m_sockets.isEmpty()) {
		qWarning() << "No sockets bound!";
		return false;
	}

	for (const SocketInfo& info : m_sockets) {
		if (info.socket->state() == QAbstractSocket::BoundState) {
			return true;
		}
	}
	qWarning() << "No sockets are in bound state!";
	return false;
}

void UdpDiscoveryServer::sendAnnouncements() {
	for (const SocketInfo& info : m_sockets) {
		sendAnnouncement(info);
	}
}

void UdpDiscoveryServer::handleDiscoveryRequest() {
	QUdpSocket* socket = qobject_cast<QUdpSocket*>(sender());
	if (!socket) {
		return;
	}

	while (socket->hasPendingDatagrams()) {
		QByteArray datagram;
		datagram.resize(socket->pendingDatagramSize());
		QHostAddress clientAddr;
		quint16 clientPort;

		socket->readDatagram(datagram.data(), datagram.size(), &clientAddr, &clientPort);

		auto jsonDoc = QJsonDocument::fromJson(datagram);
		if (jsonDoc.isNull() || !jsonDoc.isObject()) {
			qWarning() << "Received invalid discovery request from" << normalizeAddress(clientAddr) << ":" << clientPort;
			continue;
		}

		QJsonObject request = jsonDoc.object();
		if (!request.contains("type") || request["type"].toString() != "discovery_request") {
			qWarning() << "Received non-discovery request from" << normalizeAddress(clientAddr) << ":" << clientPort << " " << request["type"].toString();
			continue;
		}

		// Find which interface received this request
		const auto res = findReceivingInterface(socket);
		if (!res.has_value()) {
			qWarning() << "No interface found for socket:" << socket;
			continue;
		}
		QString receivingInterface = res.value();
		qDebug() << "Discovery request on interface:" << receivingInterface
			<< "from:" << normalizeAddress(clientAddr) << ":" << clientPort;

		// Send response from the appropriate interface
		sendDiscoveryResponse(socket, clientAddr, clientPort, receivingInterface);
	}
}

void UdpDiscoveryServer::discoverNetworkInterfaces() {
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

			// Skip IPv6 link-local addresses (fe80::/10) unless you specifically need them
			if (addr.protocol() == QAbstractSocket::IPv6Protocol && addr.isLinkLocal()) {
				continue;
			}

			NetworkInterface netIface;
			netIface.name = iface.name();
			netIface.address = addr;
			netIface.netmask = entry.netmask();
			netIface.subnet = calculateSubnet(addr, entry.netmask()).value_or("");

			m_interfaces.append(netIface);
			qDebug() << "Found interface:" << netIface.name
				<< "IP:" << netIface.address.toString()
				<< "Protocol:" << (addr.protocol() == QAbstractSocket::IPv4Protocol ? "IPv4" : "IPv6")
				<< "Subnet:" << netIface.subnet;
		}
	}
}

int UdpDiscoveryServer::bindToInterfaces() {
	int success = 0;

	for (const NetworkInterface& iface : m_interfaces) {
		QUdpSocket* socket = new QUdpSocket(this);

		// For IPv6, you might want to set socket options
		if (iface.address.protocol() == QAbstractSocket::IPv6Protocol) {
			// Enable dual-stack if needed (allows IPv4 on IPv6 socket)
			// socket->setSocketOption(QAbstractSocket::SendBufferSizeSocketOption, 65536);
		}

		// Try to bind to specific interface
		if (socket->bind(iface.address, discoveryPort(), QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)) {
			SocketInfo socketInfo;
			socketInfo.socket = socket;
			socketInfo.interface = iface;
			m_sockets.append(socketInfo);

			connect(socket, &QUdpSocket::readyRead,
				this, &UdpDiscoveryServer::handleDiscoveryRequest);

			QString protocol = (iface.address.protocol() == QAbstractSocket::IPv4Protocol) ? "IPv4" : "IPv6";
			qDebug() << "Bound to interface:" << iface.name
				<< "(" << iface.address.toString() << ":" << m_discoveryPort << ")"
				<< "Protocol:" << protocol;
			++success;
		} else {
			qWarning() << "Failed to bind to interface:" << iface.name
				<< "(" << iface.address.toString() << ")"
				<< "Error:" << socket->errorString();
			delete socket;
		}
	}

	return success;
}

int UdpDiscoveryServer::calculateIPv6PrefixLength(const QHostAddress& netmask) {
	Q_IPV6ADDR mask = netmask.toIPv6Address();
	int prefixLength = 0;

	for (int i = 0; i < 16; ++i) {
		quint8 byte = mask.c[i];
		if (byte == 0xFF) {
			prefixLength += 8;
		} else {
			// Count the leading 1 bits in this byte
			while (byte & 0x80) {
				prefixLength++;
				byte <<= 1;
			}
			break;
		}
	}

	return prefixLength;
}

std::optional<QString> UdpDiscoveryServer::calculateSubnet(const QHostAddress& ip, const QHostAddress& netmask) {
	if (ip.protocol() == QAbstractSocket::IPv4Protocol) {
		quint32 ipInt = ip.toIPv4Address();
		quint32 maskInt = netmask.toIPv4Address();
		quint32 subnetInt = ipInt & maskInt;

		QHostAddress subnet(subnetInt);
		return subnet.toString() + "/" + QString::number(countBits(maskInt));
	} else if (ip.protocol() == QAbstractSocket::IPv6Protocol) {
		// For IPv6, we need to work with the prefix length
		int prefixLength = calculateIPv6PrefixLength(netmask);
		

		// Calculate IPv6 subnet
		Q_IPV6ADDR ipv6 = ip.toIPv6Address();
		Q_IPV6ADDR maskv6 = netmask.toIPv6Address();
		Q_IPV6ADDR subnetv6;

		for (int i = 0; i < 16; ++i) {
			subnetv6.c[i] = ipv6.c[i] & maskv6.c[i];
		}

		QHostAddress subnet(subnetv6);
		return subnet.toString() + "/" + QString::number(prefixLength);
	}

	return std::nullopt;
}

int UdpDiscoveryServer::countBits(quint32 mask) {
	int count = 0;
	while (mask) {
		count += mask & 1;
		mask >>= 1;
	}
	return count;
}

std::optional<QString> UdpDiscoveryServer::findReceivingInterface(QUdpSocket* socket) {
	for (const SocketInfo& info : m_sockets) {
		if (info.socket == socket) {
			return info.interface.name;
		}
	}
	return std::nullopt;
}

QString UdpDiscoveryServer::normalizeAddress(const QHostAddress& addr) {
	if (addr.protocol() == QAbstractSocket::IPv6Protocol) {
		// Handle IPv4-mapped IPv6 addresses
		if (addr.toString().startsWith("::ffff:")) {
			return addr.toString().mid(7);
		}
		// For regular IPv6, you might want to remove zone ID if present
		QString addrStr = addr.toString();
		int zoneIndex = addrStr.indexOf('%');
		if (zoneIndex != -1) {
			return addrStr.left(zoneIndex);
		}
	}
	return addr.toString();
}

void UdpDiscoveryServer::sendDiscoveryResponse(QUdpSocket* socket, const QHostAddress& clientAddr,
	quint16 clientPort, const QString& interfaceName) {
	// Find our interface info
	NetworkInterface serverInterface;
	for (const SocketInfo& info : m_sockets) {
		if (info.socket == socket) {
			serverInterface = info.interface;
			break;
		}
	}

	//QJsonObject response;
	//response["serviceName"] = m_serviceName;
	//response["servicePort"] = m_servicePort;
	//response["serverIP"] = serverInterface.address.toString();
	//response["serverInterface"] = interfaceName;
	//response["serverSubnet"] = serverInterface.subnet;
	//response["timestamp"] = QDateTime::currentMSecsSinceEpoch();

	//QJsonDocument doc(response);
	QByteArray data = QJsonDocument(createPayload("discovery_response", socket)).toJson(QJsonDocument::Compact);

	qint64 sent = socket->writeDatagram(data, clientAddr, clientPort);
	if (sent == -1) {
		qWarning() << "Failed to send discovery response:" << socket->errorString();
	} else {
		qDebug() << "Sent discovery response from" << serverInterface.address.toString()
			<< "to" << normalizeAddress(clientAddr);
	}
}

QJsonObject UdpDiscoveryServer::createPayload(const QString& type, QUdpSocket* socket) const {
	QJsonObject announcement;
	announcement["type"] = type;
	announcement["name"] = serviceName();
	announcement["version"] = version();
	announcement["port"] = servicePort();
	announcement["host"] = socket->localAddress().toString();
	announcement["timestamp"] = QDateTime::currentSecsSinceEpoch();

	return announcement;
}

void UdpDiscoveryServer::sendAnnouncement(const SocketInfo& info) {
	QJsonDocument doc(createPayload("service_announcement", info.socket));
	QByteArray data = doc.toJson(QJsonDocument::Compact);

	// Send announcements based on the interface type
	if (info.interface.address.protocol() == QAbstractSocket::IPv4Protocol) {
		// IPv4 broadcast
		info.socket->writeDatagram(data, QHostAddress::Broadcast, discoveryPort());
	} else if (info.interface.address.protocol() == QAbstractSocket::IPv6Protocol) {
		// IPv6 multicast - use link-local multicast address
		QHostAddress ipv6Multicast("ff02::1"); // All nodes multicast
		info.socket->writeDatagram(data, ipv6Multicast, discoveryPort());

		// Alternatively, you could use site-local multicast:
		// QHostAddress ipv6Multicast("ff05::1"); // Site-local all nodes
	}
}
