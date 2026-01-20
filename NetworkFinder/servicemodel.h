#ifndef SERVICEMODEL_H
#define SERVICEMODEL_H

#include <QAbstractListModel>
#include <udpdiscoveryclient.h>

class ServiceInfoModel : public QAbstractListModel {
    Q_OBJECT

public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        HostRole,
        PortRole,
        VersionRole,
        InterfaceRole,
        SubnetRole,
        ProtocolRole,
        LastSeenRole
    };

    explicit ServiceInfoModel(UdpDiscoveryClient* discoveryClient, QObject* parent = nullptr)
        : QAbstractListModel(parent), m_discoveryClient(discoveryClient) {

        connect(discoveryClient, &UdpDiscoveryClient::serviceDiscovered,
            this, &ServiceInfoModel::onServiceChanged);

        connect(discoveryClient, &UdpDiscoveryClient::serviceUpdated,
            this, &ServiceInfoModel::onServiceChanged);

        connect(discoveryClient, &UdpDiscoveryClient::serviceRemoved,
            this, &ServiceInfoModel::onServiceRemoved);

        m_services = m_discoveryClient->getDiscoveredServices();
    }

    int rowCount(const QModelIndex& parent = QModelIndex()) const override {
        Q_UNUSED(parent);
        return m_services.size();
    }

    QVariant data(const QModelIndex& index, int role) const override {
        if (!index.isValid() || index.row() >= m_services.size())
            return QVariant();

        const ServiceInfo& service = m_services.at(index.row());
        switch (role) {
        case NameRole: return service.name;
        case HostRole: return service.host;
        case PortRole: return service.port;
        case VersionRole: return service.version;
        case InterfaceRole: return service.interface;
        case SubnetRole: return service.subnet;
        case ProtocolRole: return service.protocol;
        case LastSeenRole: return service.lastSeen;
        default: return QVariant();
        }
    }

    QHash<int, QByteArray> roleNames() const override {
        return {
            { NameRole, "name" },
            { HostRole, "host" },
            { PortRole, "port" },
            { VersionRole, "version" },
            { InterfaceRole, "interface" },
            { SubnetRole, "subnet" },
            { ProtocolRole, "protocol" },
            { LastSeenRole, "lastSeen" },
        };
    }

private slots:
    void onServiceChanged(const ServiceInfo& updated) {
        const QString key = updated.host + QLatin1Char(':') + QString::number(updated.port);
        for (int i = 0; i < m_services.size(); ++i) {
            if (m_services[i].host == updated.host && m_services[i].port == updated.port) {
                m_services[i] = updated;
                emit dataChanged(index(i), index(i));
                return;
            }
        }
        beginInsertRows(QModelIndex(), m_services.size(), m_services.size());
        m_services.append(updated);
        endInsertRows();
    }

    void onServiceRemoved(const QString& serviceId) {
        for (int i = 0; i < m_services.size(); ++i) {
            const QString id = m_services[i].host + QLatin1Char(':') + QString::number(m_services[i].port);
            if (id == serviceId) {
                beginRemoveRows(QModelIndex(), i, i);
                m_services.removeAt(i);
                endRemoveRows();
                break;
            }
        }
    }

private:
    UdpDiscoveryClient* m_discoveryClient;
    QList<ServiceInfo> m_services;
};



#endif
