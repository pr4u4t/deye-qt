#include "modbusinverter.h"
#include "inverterrepository.h"

bool isInteger(const QJsonValue& value) {
    if (!value.isDouble()) {
        return false;
    }

    double num = value.toDouble();
    return num == floor(num);
}

ModbusInverter::ModbusInverter(const InverterSettings& settings, const QJsonObject& def, QObject* parent)
    : Inverter(settings, def)
    , m_modbusDevice(nullptr) {
	qDebug() << "ModbusInverter::ModbusInverter(const InverterSettings& settings, const QJsonObject& def, QObject* parent)";
    
    if (settings.device().startsWith("tcp://", Qt::CaseSensitive)) {
        if ((m_modbusDevice = new QModbusTcpClient()) == nullptr) {
            return;
        }

        std::optional<NetworkInfo> result = parseNetworkString(settings.device());
		if (result.has_value()) {
			m_modbusDevice->setConnectionParameter(
				QModbusDevice::NetworkPortParameter,
				result.value().port
			);
			m_modbusDevice->setConnectionParameter(
				QModbusDevice::NetworkAddressParameter,
				result.value().address
			);
		} else {
			qDebug() << "Failed to parse network string";
			return;
		}
	} else {
        if ((m_modbusDevice = new QModbusRtuSerialClient()) == nullptr) {
			qDebug() << "Failed to create modbus device";
            return;
        }

        if (def.contains("settings") == false) {
			qWarning() << "Settings not found in JSON object";
            return;
        }

        if (def["settings"].isObject() == false) {
			qWarning() << "Settings is not an object";
			return;
        }

		const auto s = def["settings"].toObject();

        if (s.contains("port") == false) {
			qWarning() << "Port not found in def";
            return;
        }

        if (s["port"].isObject() == false) {
			qWarning() << "Port is not an object";
			return;
        }

        if (s["port"].toObject().contains("serial") == false) {
			qWarning() << "Serial port not found in def";
			return;
        }

        if (s["port"].toObject()["serial"].isObject() == false) {
			qWarning() << "Serial port is not an object";
            return;
        }

		const auto serial = s["port"].toObject()["serial"].toObject();

		qDebug() << "Serial port: " << settings.device() << SerialPort_parity_from_string(serial["parity"].toString()) 
                 << serial["baud"].toInt() << serial["data_bits"].toInt() << serial["stop_bits"].toInt();

        if (s.contains("server_address") == true && isInteger(s["server_address"]) == true) {
			setServerAddress(s["server_address"].toInt());
        }

        m_modbusDevice->setConnectionParameter(
            QModbusDevice::SerialPortNameParameter,
            settings.device()
        );

        m_modbusDevice->setConnectionParameter(
            QModbusDevice::SerialParityParameter,
            SerialPort_parity_from_string(serial["parity"].toString())
        );

        m_modbusDevice->setConnectionParameter(
            QModbusDevice::SerialBaudRateParameter,
            serial["baud"].toInt()
        );

        m_modbusDevice->setConnectionParameter(
            QModbusDevice::SerialDataBitsParameter,
            serial["data_bits"].toInt()
        );

        m_modbusDevice->setConnectionParameter(
            QModbusDevice::SerialStopBitsParameter,
            serial["stop_bits"].toInt()
        );
    }
    
    if(m_modbusDevice == nullptr){
        qDebug() << "Failed to create modbus device";
        return;
    }

    setSensors(createSensorList(def));

    m_modbusDevice->setTimeout(def["settings"]["response_time"].toInt());
    m_modbusDevice->setNumberOfRetries(def["settings"]["number_of_retries"].toInt());

    QObject::connect(m_modbusDevice, &QModbusClient::errorOccurred, [this](QModbusDevice::Error) {
        qDebug() << this->m_modbusDevice->errorString();
        emit error(this->m_modbusDevice->errorString());
    });

    QObject::connect(m_modbusDevice, &QModbusClient::stateChanged, this, &ModbusInverter::stateChanged);
}

ModbusInverter::ModbusInverter(const QJsonObject& def, const QString& uri, const QString& name)
    : Inverter(InverterSettings(), def) {
	qDebug() << "ModbusInverter::ModbusInverter(const QJsonObject& def, const QString& uri, const QString& name)";
	
    /*
    if (settings.isEmpty()) {
		qDebug() << "settings was empty";
		return;
	}
	if (!settings.contains("device")) {
		qDebug() << "device not found in settings";
		return;
	}
	if (!settings.contains("parity")) {
		qDebug() << "parity not found in settings";
		return;
	}
	if (!settings.contains("baud")) {
		qDebug() << "baud not found in settings";
		return;
	}
	if (!settings.contains("dataBits")) {
		qDebug() << "dataBits not found in settings";
		return;
	}
	if (!settings.contains("stopBits")) {
		qDebug() << "stopBits not found in settings";
		return;
	}
    */
}

ModbusInverter::~ModbusInverter(){
    qDebug() << "ModbusInverter::~ModbusInverter()";
    if(m_modbusDevice){
        m_modbusDevice->disconnectDevice();
        delete m_modbusDevice;
    }
}

void ModbusInverter::stateChanged(int state) const {
	qDebug() << "ModbusInverter::stateChanged(int state) const";
	switch (state) {
	case QModbusDevice::ConnectedState:
		qDebug() << "Connected";
		emit connected();
		break;
	case QModbusDevice::UnconnectedState:
		qDebug() << "Disconnected";
		emit disconnected();
		break;
	case QModbusDevice::ConnectingState:
		qDebug() << "Connecting";
		break;
	case QModbusDevice::ClosingState:
		qDebug() << "Closing";
		break;
	default:
		qDebug() << "Unknown state: " << state;
		break;
	}
}

std::optional<NetworkInfo> ModbusInverter::parseNetworkString(const QString& str) const {
    // Regular expression to match "protocol://address:port"
    QRegularExpression re("^(tcp)://([^:]+):(\\d+)$");
    QRegularExpressionMatch match = re.match(str);

    if (match.hasMatch()) {
        NetworkInfo info;
        info.protocol = match.captured(1);
        info.address = match.captured(2);
        bool ok;
        info.port = match.captured(3).toInt(&ok);

        if (ok) {
            return info;
        }
    }

    return std::nullopt;
}

bool ModbusInverter::connectDevice(){
    qDebug() << "bool Deye::connectDevice()";
    if (!m_modbusDevice->connectDevice()) {
        qDebug() << QString("Connect failed: %1").arg(m_modbusDevice->errorString());
        return false;
    }

    return true;
}

void ModbusInverter::readById(const QString& uid) {
	qDebug() << "ModbusInverter::readById(const QString& uid)";
	for (const auto& sensor : sensors()) {
		if (sensor.uniqueId() == uid) {
			read(sensor.address(), sensor.typeLength(), false);
			return;
		}
	}
	qDebug() << "Sensor with unique ID" << uid << "not found";
}

bool ModbusInverter::isConnected() const {
    return m_modbusDevice->state() == QModbusDevice::ConnectedState;
}

QModbusDataUnit ModbusInverter::readRequest(int startAddress, int numRegisters){
    return QModbusDataUnit(QModbusDataUnit::HoldingRegisters, startAddress, numRegisters);
}

void ModbusInverter::onReadReady(QModbusReply* reply, int startAddress, bool rep){
    auto k = find(startAddress);

    if (reply == nullptr){
        qDebug() << "reply was empty";
        emit sensorUpdated(sensors()[k], "reply was empty");
		updateSensor(sensors()[k], "reply was empty");
        return;
    }

    if (reply->error() == QModbusDevice::NoError) {
        qDebug() << "processing reply for address: " << startAddress;
        const QModbusDataUnit unit = reply->result();
        
        auto d = m_ops.indexOf(startAddress);
        if(d != -1){
            qDebug() << "removing startAddress:" << startAddress << "from queue";
            m_ops.removeAt(d);
        } else {
            qDebug() << "address:" << startAddress <<" not found on stack";
        }
            
        if(k != -1){
            qDebug() << "address: " << startAddress << "found";
            updateSensor(sensors()[k], unit);
        } else {
            qDebug() << "address: " << startAddress << "not found";
        }
    } else {
        qDebug() << "Read error for address: " << startAddress;
        
        auto d = m_ops.indexOf(startAddress);
        if(d != -1){
            m_ops.removeAt(d);
        }

        if (reply->error() == QModbusDevice::ProtocolError) {
            qDebug() << QString("Read response error: %1 (Modbus exception: 0x%2)").
                                    arg(reply->errorString()).
                                    arg(reply->rawResult().exceptionCode(), -1, 16);
        } else {
            qDebug() << QString("Read response error: %1 (code: 0x%2)").
                                    arg(reply->errorString()).
                                    arg(reply->error(), -1, 16);
        }

		emit sensorUpdated(sensors()[k], reply->errorString());
		updateSensor(sensors()[k], reply->errorString());
    }

    reply->deleteLater();
    
    if(m_ops.size() == 0 && rep == true){
        qDebug() << "report ready emitting signal";
        qDebug() << data();
        emit reportReady(data());
    }else{
        qDebug() << "ops queue: " << m_ops.size() << " " << m_ops;
    }
}

void ModbusInverter::read(int startAddress, int numRegisters, bool rep){
    if (m_modbusDevice == nullptr){
        qWarning() << "modbusDevice not initialized";
        return;
    }

    if (auto *reply = m_modbusDevice->sendReadRequest(readRequest(startAddress, numRegisters), serverAddress())) {
        if (!reply->isFinished()){
            m_ops.push(startAddress);
            QObject::connect(reply, &QModbusReply::finished, [this, reply, startAddress, rep](){
                qDebug() << "Reply finished for: " << startAddress;
                this->onReadReady(reply, startAddress, rep);
            });
        } else {
            qDebug() << "broadcast replies return immediately";
            delete reply; // broadcast replies return immediately
        }
    } else {
        qCritical() << QString("Read error: %1 for address: %2").arg(m_modbusDevice->errorString()).arg(startAddress);
    }
}

int ModbusInverter::find(int address) const{
    for(int i = 0, end = sensors().size(); i < end; ++i){
        if(sensors()[i].address() == address) {
            return i;
        }
    }

    return -1;
}

const QVector<Sensor> ModbusInverter::createSensorList(const QJsonObject& def) const {
    const auto map = def["map"].toArray();
    QVector<Sensor> ret;

    for (const auto& item : map) {
        const auto obj = item.toObject();
        Sensor sensor(obj);
        if (sensor.name().isEmpty()) {
            qWarning() << "Sensor name is empty";
            continue;
        }

        if (sensor.scalingFactor() == 0.0f) {
            qWarning() << "Sensor scaling factor is zero for sensor:" << sensor.name();
            continue;
        }

        if (sensor.address() == -1) {
            qWarning() << "Sensor address is -1 for sensor:" << sensor.name();
            continue;
        }

        if (sensor.type() == SensorDataType::INVALID) {
            qWarning() << "Sensor type is invalid for sensor:" << sensor.name();
            continue;
        }

        ret.push_back(sensor);
    }

    return ret;
}

float ModbusInverter::sensorValue(const /*signed*/ qint16 data, float scale) const{
    return static_cast<float>(data)*scale;
}

float ModbusInverter::sensorValue(const /*unsigned*/ quint16 data, float scale) const{
    return static_cast<float>(data)*scale;
}

float ModbusInverter::sensorValue(const /*signed*/ qint16 low, const qint16 high, float scale) const{
    SensorData tmp;
    tmp.words.low = low;
    tmp.words.high = high;
    return static_cast<float>(tmp.data)*scale;
}

void ModbusInverter::updateSensor(const Sensor &sensor, const QModbusDataUnit& unit) {
    qDebug() << "Update sensor " << sensor.address();
    
    switch(sensor.type()){
        case SensorDataType::SSHORT:
        case SensorDataType::SHORT:
            data()[sensor.uniqueId()] = sensorValue(static_cast<qint16>(unit.value(0)), sensor.scalingFactor());
            break;
        case SensorDataType::USHORT:
            data()[sensor.uniqueId()] = sensorValue(static_cast<quint16>(unit.value(0)), sensor.scalingFactor());
            break;
        case SensorDataType::DWORD:
            if(unit.valueCount() != 2){
                qCritical() << "Invalid values count for DWORD" << unit.valueCount();
                emit sensorUpdated(sensor, "Invalid values count for DWORD");
                return;
            }
            data()[sensor.uniqueId()] = sensorValue(static_cast<qint16>(unit.value(0)), static_cast<qint16>(unit.value(1)), sensor.scalingFactor());
            break;
    }

	emit sensorUpdated(sensor, data()[sensor.uniqueId()].toDouble());
}

void ModbusInverter::disconnectDevice() {
	if (m_modbusDevice) {
        m_modbusDevice->disconnectDevice();
	}
}

bool ModbusInverter::readReport(){
    qDebug() << "Performing read request, current ops: " << m_ops.size();
    if (isConnected() == false) {
		qDebug() << "Device not connected";
		return false;
    }

    if (isBusy() == true) {
		qDebug() << "Device is busy";
		return false;
    }

    for(const auto& sensor : sensors()){
        switch(sensor.type()){
            case SensorDataType::SHORT:
            case SensorDataType::USHORT:
            case SensorDataType::SSHORT:
                read(sensor.address(), sensor.typeLength());
                break;
            case SensorDataType::DWORD:
                read(sensor.address(), sensor.typeLength());
                break;
        }
    }

    return true;
}

void ModbusInverter::updateSensor(const Sensor& sensor, const QString& err) {
	data()[sensor.uniqueId()] = err;
}