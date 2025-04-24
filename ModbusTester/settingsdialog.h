// Copyright (C) 2017 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QtSerialBus/qtserialbusglobal.h>
#include <QDialog>
#if QT_CONFIG(modbus_serialport)
#include <QSerialPort>
#endif

#include <QJsonObject>

QT_BEGIN_NAMESPACE

namespace Ui {
    class SettingsDialog;
}

QT_END_NAMESPACE

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    struct Settings {
    public:
        #if QT_CONFIG(modbus_serialport)
        int parity = QSerialPort::EvenParity;
        int baud = QSerialPort::Baud19200;
        int dataBits = QSerialPort::Data8;
        int stopBits = QSerialPort::OneStop;
        #endif
        int responseTime = 1000;
        int numberOfRetries = 3;

        QJsonObject toJson() const {
            QJsonObject json;

            #if QT_CONFIG(modbus_serialport)
            QJsonObject serial;
            serial["parity"] = parityToString(static_cast<QSerialPort::Parity>(parity));
            serial["baud"] = baud;
            serial["data_bits"] = dataBits;
            serial["stop_bits"] = stopBits;
            #endif

            QJsonObject settings;
            settings["response_time"] = responseTime;
            settings["number_of_retries"] = numberOfRetries;

            QJsonObject port;
			port["serial"] = serial;
			settings["port"] = port;

            return settings;
        }

		void fromJson(const QJsonObject& json) {
			qDebug() << "Settings::fromJson(const QJsonObject& json)";
			qDebug() << "json:" << json;

			if (json.contains("response_time")) {
				responseTime = json["response_time"].toInt();
			}

			if (json.contains("number_of_retries")) {
				numberOfRetries = json["number_of_retries"].toInt();
			}

            #if QT_CONFIG(modbus_serialport)
            if (json.contains("port") == false) {
				qWarning() << "Port not found in settings";
                return;
            }

			const auto port = json["port"].toObject();
            if (port.contains("serial") == false) {
				qWarning() << "Serial port not found in settings";
                return;
            }

			const auto serial = port["serial"].toObject();
			parity = parityFromString(serial["parity"].toString());
			baud = serial["baud"].toInt();
			dataBits = serial["data_bits"].toInt();
			stopBits = serial["stop_bits"].toInt();
			
            #endif
		}

    protected:
        QSerialPort::Parity parityFromString(const QString& str) const {
            if (str.toLower() == "none") {
                return QSerialPort::Parity::NoParity;
            }

            if (str.toLower() == "even") {
                return QSerialPort::Parity::EvenParity;
            }

            if (str.toLower() == "odd") {
                return QSerialPort::Parity::OddParity;
            }
            
            if (str.toLower() == "") {
				return QSerialPort::Parity::SpaceParity; 
            }

            if (str.toLower() == "mark") {
                return QSerialPort::Parity::MarkParity;
            }

			return QSerialPort::Parity::NoParity; // Default or error case
        }

		QString parityToString(QSerialPort::Parity parity) const {
			switch (parity) {
			case QSerialPort::NoParity: return "none";
			case QSerialPort::EvenParity: return "even";
			case QSerialPort::OddParity: return "odd";
			case QSerialPort::MarkParity: return "mark";
			case QSerialPort::SpaceParity: return "space";
			default: return "none"; // Default or error case
			}
		}
    };

    explicit SettingsDialog(QWidget *parent = nullptr);
    ~SettingsDialog();

    Settings settings() const;

    void updateSettings(const QJsonObject& setts);

protected slots:

    void changeSettings();

signals:

	void settingsChanged(const Settings& settings);

protected:
	void fillFromSettings(const Settings& settings);

private:
    Settings m_settings;
    Ui::SettingsDialog *ui = nullptr;
};

#endif // SETTINGSDIALOG_H
