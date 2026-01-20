#ifndef DEYE_H
#define DEYE_H

#include <QCommandLineParser>
#include <QModbusRtuSerialClient>
#include <QModbusTcpClient>
#include <QSerialPortInfo>
#include <QVariant>
#include <QtLogging>
#include <QJsonObject>
#include <QVector>
#include <QStack>

#include "utils.h"
#include "settings.h"
#include "inverter.h"

struct NetworkInfo {
    QString protocol;
    QString address;
    int port;
};

class ModbusInverter :  public Inverter {
    
    Q_OBJECT

    /*
    Q_PROPERTY(QString connectionType READ connectionType WRITE setConnectionType NOTIFY connectionTypeChanged)
    Q_PROPERTY(QString serialPort READ serialPort WRITE setSerialPort NOTIFY serialPortChanged)
    */
    /*
    Q_PROPERTY(int baudRate READ baudRate WRITE setBaudRate NOTIFY baudRateChanged)
    Q_PROPERTY(int parity READ parity WRITE setParity NOTIFY parityChanged)
    Q_PROPERTY(int stopBits READ stopBits WRITE setStopBits NOTIFY stopBitsChanged)
    Q_PROPERTY(int dataBits READ dataBits WRITE setDataBits NOTIFY dataBitsChanged)
    Q_PROPERTY(QString ipAddress READ ipAddress WRITE setIpAddress NOTIFY ipAddressChanged)
    Q_PROPERTY(int port READ port WRITE setPort NOTIFY portChanged)
    Q_PROPERTY(int serverAddress READ serverAddress WRITE setServerAddress NOTIFY serverAddressChanged)
    */
public:
    ModbusInverter(const InverterSettings& settings, const QJsonObject& def, QObject* parent = nullptr);

    ModbusInverter(const QJsonObject& def, const QString& uri, const QString& name);

    virtual ~ModbusInverter();

    Q_INVOKABLE bool connectDevice() override;

    Q_INVOKABLE void disconnectDevice() override;

	Q_INVOKABLE bool isBusy() const override { return m_ops.size() > 0; }

    bool readReport() override;

    Q_INVOKABLE bool isConnected() const override;

	QString errorString() const override {
		return (m_modbusDevice != nullptr) ? m_modbusDevice->errorString() : QString();
	}

    Q_INVOKABLE virtual void readById(const QString& uid) override;

protected slots:

    void onReadReady(QModbusReply* reply, int startAddress, bool rep = true);

    void stateChanged(int state) const;

protected:
    void read(int startAddress, int numRegisters, bool rep = true);

    QModbusDataUnit readRequest(int startAddress, int numRegisters);

    int find(int address) const; 

    void updateSensor(const Sensor &sensor, const QModbusDataUnit& unit);

	void updateSensor(const Sensor& sensor, const QString& err);

	int serverAddress() const { return m_serverAddress; }

	void setServerAddress(int serverAddress) { m_serverAddress = serverAddress; }
/*
signals:
    void connectionTypeChanged();

    void serialPortChanged();
    
    void baudRateChanged();
    
    void parityChanged();
    
    void stopBitsChanged();
    
    void dataBitsChanged();
    
    void ipAddressChanged();
    
    void portChanged();
    
    void serverAddressChanged();
*/

private:
    float sensorValue(const /*signed*/ qint16 data, float scale) const; //<<<--- signed short
    float sensorValue(const /*unsigned*/ quint16 data, float scale) const; //<<<--- unsigned short
    float sensorValue(const /*signed*/ qint16 low, const qint16 high, float scale) const;

    std::optional<NetworkInfo> parseNetworkString(const QString& str) const;

    const QVector<Sensor> createSensorList(const QJsonObject& def) const;
    QModbusClient* m_modbusDevice = nullptr;
    QStack<int> m_ops;
	int m_serverAddress = 1;
};

#endif
