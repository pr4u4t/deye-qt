#ifndef SERIALMANAGER_H
#define SERIALMANAGER_H

#include <QObject>
#include <QSerialPortInfo>
#include <QJsonObject>
#include <QJsonArray>

class SerialPortManager : public QObject {
    Q_OBJECT

public:
    SerialPortManager(QObject* parent = nullptr) 
        : QObject(parent) {
		qDebug() << "SerialPortManager::SerialPortManager(QObject* parent)";
        refresh();
    }

    // Get the ports information as a QJsonArray
    Q_INVOKABLE QJsonArray portsInfo() const {
		qDebug() << "SerialPortManager::portsInfo()";
        return m_portsInfo;
    }

	Q_INVOKABLE QStringList portNames() const {
		qDebug() << "SerialPortManager::portNames()";
		QStringList names;
		for (const auto& port : m_portsInfo) {
			names.append(port.toObject()["portName"].toString());
		}
		return names;
	}

public slots:
    // Refresh the serial port information
    Q_INVOKABLE void refresh() {
		qDebug() << "Refreshing serial ports information...";
        m_portsInfo = QJsonArray(); // Clear previous data
        const QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();

        for (const QSerialPortInfo& port : ports) {
            QJsonObject portInfo;
            portInfo["portName"] = port.portName();
            portInfo["systemLocation"] = port.systemLocation();
            portInfo["description"] = port.description();
            portInfo["manufacturer"] = port.manufacturer();
            portInfo["serialNumber"] = port.serialNumber();
            portInfo["vendorIdentifier"] = QString::number(port.vendorIdentifier(), 16);
            portInfo["productIdentifier"] = QString::number(port.productIdentifier(), 16);
			//portInfo["isBusy"] = port.
            m_portsInfo.append(portInfo);
        }

        emit portsInfoChanged();
    }

signals:
    void portsInfoChanged();

private:
    QJsonArray m_portsInfo;
};

#endif
