// Copyright (C) 2017 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settingsdialog.h"
#include "writeregistermodel.h"
#include "connectionindicator.h"
#include "manualdialog.h"
#include "editdialog.h"
#include "comboboxrenderer.h"
#include "doublespinrenderer.h"
#include "intspinboxrenderer.h"
#include "appsettings.h"

#include <QModbusTcpClient>
#if QT_CONFIG(modbus_serialport)
#    include <QModbusRtuSerialClient>
#    include <QSerialPortInfo>
#endif
#include <QStandardItemModel>
#include <QStatusBar>
#include <QUrl>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QJsonArray>
#include <QCloseEvent>

using namespace Qt::StringLiterals;

enum ModbusConnection {
    Serial,
    Tcp
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_ui(new Ui::MainWindow){
    qDebug() << "MainWindow::MainWindow(QWidget *parent)";
    m_ui->setupUi(this);

    if ((m_settingsDialog = new SettingsDialog(this)) == nullptr) {
        qDebug() << "Failed to create settins dialog";
        return;
    }

    initActions();

    //m_writeModel = new WriteRegisterModel(this);
    //m_writeModel->setStartAddress(m_ui->writeAddress->value());
    //m_writeModel->setNumberOfValues(m_ui->writeSize->currentText());

    //m_ui->writeValueTable->setModel(m_writeModel);
    //m_ui->writeValueTable->hideColumn(2);
    //connect(m_writeModel, &WriteRegisterModel::updateViewport,
    //        m_ui->writeValueTable->viewport(), QOverload<>::of(&QWidget::update));

    if ((m_readModel = new QStandardItemModel()) == nullptr) {
        qDebug() << "Failed to create read model";
        return;
    }

    m_readModel->setColumnCount(9);

    // Set horizontal headers (column headers)
    QStringList headers = { "name", "unit", "device_class", "id", "unique_id",
                      "scale_factor", "register", "data_type", "value" };
    m_readModel->setHorizontalHeaderLabels(headers);

    m_ui->readValue->setModel(m_readModel);
    m_ui->readValue->horizontalHeader()->setVisible(true);

    //m_ui->writeTable->addItem(tr("Coils (2)"), QModbusDataUnit::Coils);
    //m_ui->writeTable->addItem(tr("Discrete Inputs (1)"), QModbusDataUnit::DiscreteInputs);
    //m_ui->writeTable->addItem(tr("Input Registers (3)"), QModbusDataUnit::InputRegisters);
    //m_ui->writeTable->addItem(tr("Holding Registers (4)"), QModbusDataUnit::HoldingRegisters);

    m_ui->portEdit->setToolTip(tr("For serial connection enter COM port name\n"
    "(eg. COM1, ttyS0, etc).\n"
    "For TCP connection enter\n<ip address>:<port> pair."));

    #if QT_CONFIG(modbus_serialport)
    m_ui->connectType->setCurrentIndex(0);
    onConnectTypeChanged(0);
    #else
    // lock out the serial port option
    ui->connectType->setCurrentIndex(1);
    onConnectTypeChanged(1);
    ui->connectType->setEnabled(false);
    #endif

    //auto *model = new QStandardItemModel(0, 1, this);
    //for (int i = 1; i <= 10; ++i) {
    //    model->appendRow(new QStandardItem(QString::number(i)));
    //}

    //m_ui->writeSize->setModel(model);
    //m_ui->writeSize->setCurrentText(u"10"_s);
    //connect(m_ui->writeSize, &QComboBox::currentTextChanged,
    //        m_writeModel, &WriteRegisterModel::setNumberOfValues);

    //connect(m_ui->writeAddress, &QSpinBox::valueChanged, m_writeModel, &WriteRegisterModel::setStartAddress);
    //connect(m_ui->writeAddress, &QSpinBox::valueChanged, this, [this, model](int i) {
    //    int lastPossibleIndex = 0;
    //    const int currentIndex = m_ui->writeSize->currentIndex();
    //    for (int ii = 0; ii < 10; ++ii) {
    //        if (ii < (10 - i)) {
    //            lastPossibleIndex = ii;
    //            model->item(ii)->setEnabled(true);
    //        } else {
    //            model->item(ii)->setEnabled(false);
    //        }
    //    }
    //    if (currentIndex > lastPossibleIndex)
    //        m_ui->writeSize->setCurrentIndex(lastPossibleIndex);
    //});
	m_ui->writeButton->setEnabled(false);
    m_ui->readValue->setAlternatingRowColors(true);
    createStatusWidget();
    //m_inverter = new Deye();

	connect(m_ui->clearButton, &QPushButton::clicked, this, [this]() {
		m_ui->logView->clear();
	});

    StatusColorDelegate* delegate = new StatusColorDelegate(m_ui->readValue);
    m_ui->readValue->setItemDelegate(delegate);

    m_ui->readValue->setItemDelegateForColumn(1, new ComboBoxDelegate({ "\u00B0C", "%", "V", "A", "W", "kWh"}, m_ui->readValue));
    m_ui->readValue->setItemDelegateForColumn(2, new ComboBoxDelegate({ "temperature", "battery", "current", "power", "voltage", "energy"}, m_ui->readValue));
	m_ui->readValue->setItemDelegateForColumn(5, new DoubleSpinBoxDelegate(0.0, 1.0, 0.01, 2, m_ui->readValue));
    m_ui->readValue->setItemDelegateForColumn(6, m_spinBoxDelegate = new IntegerSpinBoxDelegate(0, 1000, 1, m_ui->readValue));
    m_ui->readValue->setItemDelegateForColumn(7, new ComboBoxDelegate({ "SHORT", "USHORT", "SSHORT", "DWORD"}, m_ui->readValue));

    m_ui->logView->setReadOnly(true);

	m_ui->testButton->setHidden(true);
	QSettings settings = localIniSettings();
	restoreSettings(settings);
}

void MainWindow::saveSettings(QSettings& settings) const {
    settings.setValue("MainWindow/geometry", saveGeometry());
    settings.setValue("MainWindow/windowState", saveState());
    settings.setValue("MainWindow/layout", m_ui->splitter->saveState());
}

void MainWindow::restoreSettings(QSettings& settings) {
    if (settings.contains("MainWindow/geometry")) {
        restoreGeometry(settings.value("MainWindow/geometry").toByteArray());
    } else {
        setMinimumSize(800, 600); // Default size
    }

    if (settings.contains("MainWindow/windowState")) {
        restoreState(settings.value("MainWindow/windowState").toByteArray());
    }

	if (settings.contains("MainWindow/layout")) {
		m_ui->splitter->restoreState(settings.value("MainWindow/layout").toByteArray());
	}
}

void MainWindow::closeEvent(QCloseEvent* event) {
	qDebug() << "MainWindow::closeEvent(QCloseEvent* event)";
    QSettings settings = localIniSettings();
    saveSettings(settings);
    event->accept();
}

QStringList MainWindow::serialportNameList() const {
	qDebug() << "MainWindow::serialportNameList()";
    QStringList portNamesList;

    foreach(const QSerialPortInfo & port, QSerialPortInfo::availablePorts()) {
        portNamesList << port.portName();
    }

    return portNamesList;
}

MainWindow::~MainWindow(){
	qDebug() << "MainWindow::~MainWindow()";
    if (m_inverter != nullptr) {
        m_inverter->disconnectDevice();
        delete m_inverter;
    }

    if (m_ui != nullptr) {
        delete m_ui;
    }
}

void MainWindow::errorOccurred(const QString& error) {
	qDebug() << "Error occurred:" << error;
    *this << error;
}

void MainWindow::openMap() {
    // Create a file dialog to select a JSON file
    QString fileName = QFileDialog::getOpenFileName(
        this,                                // Parent widget
        "Open JSON File",                    // Dialog title
        "",                                  // Default directory (empty for system default)
        "JSON Files (*.json)"                // File filter
    );

    if (fileName.isEmpty()) {
        return; // User canceled the dialog
    }

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
		qDebug() << "Failed to open file:" << file.errorString();
        QMessageBox::critical(this, "Error", "Failed to open file: " + file.errorString());
        return;
    }

    // Read the entire file content
    QTextStream stream(&file);
    QString jsonContent = stream.readAll();
    file.close();

    // Parse JSON data
    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonContent.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
		qDebug() << "Failed to parse JSON:" << parseError.errorString();
        QMessageBox::critical(this, "JSON Error", "Failed to parse JSON: " + parseError.errorString());
        return;
    }

    if (!jsonDoc.isObject()) {
		qDebug() << "Root is not a JSON object";
        QMessageBox::critical(this, "JSON Error", "Root is not a JSON object");
        return;
    }

	if (jsonDoc.object().contains("map") == false) {
		qDebug() << "Invalid JSON object: missing map.";
		QMessageBox::critical(this, "JSON Error", "Invalid JSON object: missing map.");
		return;
	}

    if (jsonDoc.object()["map"].isArray() == false) {
		qDebug() << "Invalid JSON object: map is not an array.";
		QMessageBox::critical(this, "JSON Error", "Invalid JSON object: map is not an array.");
		return;
    }

    // Extract JSON object and process data
    QJsonArray jarr = jsonDoc.object()["map"].toArray();
    qDebug() << "JSON contains" << jarr.size() << "elements";

	const auto o = jsonDoc.object();
	m_ui->manufacturer->setText(o["manufacturer"].toString());
	m_ui->model->setText(o["model"].toString());

    m_readModel->removeRows(0, m_readModel->rowCount());

    for (int i = 0; i < jarr.size(); ++i) {
        const auto& row = jarr[i];
        if (row.isObject()) {
            auto value = rowFromJsonObject(row.toObject());
            if (value.has_value() == false) {
                qDebug() << "invalid row found in map";
                continue;
            }

            if (value.value().size() != 9) {
                qDebug() << "map row to short expected 9 got: " << value.value().size();
                continue;
            }

            m_readModel->appendRow(value.value());
        } else {
            qDebug() << "Invalid value in map at: " << i << " got " << row.type() << " expected object";
        }
    }

    if (jsonDoc.object().contains("settings") == false) {
		qWarning() << "Settings not found in JSON";
		QMessageBox::warning(this, "JSON Error", "Settings not found in JSON");
        return;
    }

    qDebug() << jsonDoc.object()["settings"].toObject();

    m_settingsDialog->updateSettings(jsonDoc.object()["settings"].toObject());

    setPath(fileName);
}

bool MainWindow::isKeyIntValue(const QJsonObject& jsonObj, const QString& key) const {
    if (!jsonObj.contains(key) || !jsonObj[key].isDouble()) {
        return false;
    }
	// Check if the value is an integer
    double value = jsonObj[key].toDouble();
    return floor(value) == value;
}

std::optional<QList<QStandardItem*>> MainWindow::rowFromJsonObject(const QJsonObject & object) const {
    QList<QStandardItem*> ret;

    if (!object.contains("name")) {
        qDebug() << "Missing 'name' field";
        return std::nullopt;
    }
    if (!object.contains("unit")) {
        qDebug() << "Missing 'unit' field";
        return std::nullopt;
    }
    if (!object.contains("device_class")) {
        qDebug() << "Missing 'device_class' field";
        return std::nullopt;
    }
    if (!object.contains("id")) {
        qDebug() << "Missing 'id' field";
        return std::nullopt;
    }
    if (!object.contains("unique_id")) {
        qDebug() << "Missing 'unique_id' field";
        return std::nullopt;
    }
    if (!object.contains("scale_factor")) {
        qDebug() << "Missing 'scale_factor' field";
        return std::nullopt;
    }
    if (!object.contains("register")) {
        qDebug() << "Missing 'register' field";
        return std::nullopt;
    }
    if (!object.contains("data_type")) {
        qDebug() << "Missing 'data_type' field";
        return std::nullopt;
    }

    // Now check for correct types
    if (!object["name"].isString()) {
        qDebug() << "Field 'name' is not a string";
        return std::nullopt;
    }
    if (!object["unit"].isString()) {
        qDebug() << "Field 'unit' is not a string";
        return std::nullopt;
    }
    if (!object["device_class"].isString()) {
        qDebug() << "Field 'device_class' is not a string";
        return std::nullopt;
    }
    if (!object["id"].isString()) {
        qDebug() << "Field 'id' is not a string";
        return std::nullopt;
    }
    if (!object["unique_id"].isString()) {
        qDebug() << "Field 'unique_id' is not a string";
        return std::nullopt;
    }
    if (!object["scale_factor"].isDouble()) {
        qDebug() << "Field 'scale_factor' is not a double";
        return std::nullopt;
    }
    if (!isKeyIntValue(object, "register")) {
        qDebug() << "Field 'register' is not an integer";
        return std::nullopt;
    }
    if (!object["data_type"].isString()) {
        qDebug() << "Field 'data_type' is not a string";
        return std::nullopt;
    }

    double scale;
    if ((scale = object["scale_factor"].toDouble(-1.0f)) <= 0.0f) {
        qDebug() << "map invalid scale factor value:" << scale;
        return std::nullopt;
    }

    int reg;
    if ((reg = object["register"].toInt(-1)) <= 0) {
        qDebug() << "map invalid register value:" << reg;
        return std::nullopt;
    }

    ret << new QStandardItem(object["name"].toString()) << new QStandardItem(object["unit"].toString()) << new QStandardItem(object["device_class"].toString())
        << new QStandardItem(object["id"].toString()) << new QStandardItem(object["unique_id"].toString()) << new QStandardItem(QString("%1").arg(object["scale_factor"].toDouble()))
        << new QStandardItem(QString("%1").arg(object["register"].toInt())) << new QStandardItem(object["data_type"].toString()) << new QStandardItem();

    return ret;
}

void MainWindow::reportReady(const QJsonObject& report) {
	qDebug() << "reportReady";
}

bool MainWindow::beforeAddRow(const EditDialog::Data& data) const {
    if (m_readModel->findItems(data.name, Qt::MatchExactly).isEmpty() != true) {
        qWarning() << "Item already exists";
        QMessageBox::warning(const_cast<MainWindow*>(this), "Item already exists", QString("Item with name: %1 already exists").arg(data.name));
		return false;
    }

    if (m_readModel->findItems(data.id, Qt::MatchExactly).isEmpty() != true) {
        qWarning() << "Item already exists";
        QMessageBox::warning(const_cast<MainWindow*>(this), "Item already exists", QString("Item with id: %1 already exists").arg(data.id));
		return false;
    }

    if (m_readModel->findItems(data.uniqueId, Qt::MatchExactly).isEmpty() != true) {
        qWarning() << "Item already exists";
        QMessageBox::warning(const_cast<MainWindow*>(this), "Item already exists", QString("Item with unique id: %1 already exists").arg(data.uniqueId));
		return false;
    }

    return true;
}

void MainWindow::setRow(const EditDialog::Data& data, const QModelIndex& idx) {
	if (idx.isValid() == false) {
		qDebug() << "Invalid index";
		return;
	}
	m_readModel->setData(m_readModel->index(idx.row(), 0), data.name);
	m_readModel->setData(m_readModel->index(idx.row(), 1), data.unit);
	m_readModel->setData(m_readModel->index(idx.row(), 2), data.deviceClass);
	m_readModel->setData(m_readModel->index(idx.row(), 3), data.id);
	m_readModel->setData(m_readModel->index(idx.row(), 4), data.uniqueId);
	m_readModel->setData(m_readModel->index(idx.row(), 5), QString("%1").arg(data.scaleFactor));
	m_readModel->setData(m_readModel->index(idx.row(), 6), QString("%1").arg(data.registerAddress));
	m_readModel->setData(m_readModel->index(idx.row(), 7), data.dataType);
}

void MainWindow::readValueContextMenuRequested(const QPoint& pos) {
	qDebug() << "readValueContextMenuRequested";
    QModelIndex index = m_ui->readValue->indexAt(pos);
    QMenu contextMenu(this);

    contextMenu.addAction("Add", this, [this, index]() {
        EditDialog edit;

        if (edit.exec() != QMessageBox::Accepted) {
			qDebug() << "Dialog declined";
			return;
        }

        auto data = edit.data();

        if (beforeAddRow(data) != true) {
			qDebug() << "Failed to add row";
			return;
        }

        if (m_readModel->insertRow(m_readModel->rowCount()) != false) {
			auto item = m_readModel->index(m_readModel->rowCount() - 1, 0);
			if (item.isValid() != true) {
				qDebug() << "Failed to get item";
				return;
			}

			setRow(data, item);
		
			m_ui->readValue->scrollToBottom();
        } else {
			qDebug() << "Failed to insert row";
        }
    });

    contextMenu.addAction("Insert before", this, [this, index]() {
        EditDialog edit;

        if (edit.exec() != QMessageBox::Accepted) {
            qDebug() << "Dialog declined";
            return;
        }

        auto data = edit.data();

        if (beforeAddRow(data) != true) {
            qDebug() << "Failed to add row";
            return;
        }

        if (m_readModel->insertRow(index.row()-1) != false) {
            auto item = m_readModel->index(m_readModel->rowCount() - 1, 0);
            if (item.isValid() != true) {
                qDebug() << "Failed to get item";
                return;
            }

            setRow(data, item);

            m_ui->readValue->scrollToBottom();
        } else {
            qDebug() << "Failed to insert row";
        }
    })->setEnabled(index.isValid() && index.row() > 0);
        
    contextMenu.addAction("Insert after", this, [this, index]() {
        EditDialog edit;

        if (edit.exec() != QMessageBox::Accepted) {
            qDebug() << "Dialog declined";
            return;
        }

        auto data = edit.data();

        if (beforeAddRow(data) != true) {
            qDebug() << "Failed to add row";
            return;
        }

        if (m_readModel->insertRow(m_readModel->rowCount()) != false) {
            auto item = m_readModel->index(m_readModel->rowCount() - 1, 0);
            if (item.isValid() != true) {
                qDebug() << "Failed to get item";
                return;
            }

            setRow(data, item);

            m_ui->readValue->scrollToBottom();
        } else {
            qDebug() << "Failed to insert row";
        }
    })->setEnabled(index.isValid());

    contextMenu.addAction("Edit", this, [this, index]() {
		int row = index.row();
		if (row >= 0 && row < m_readModel->rowCount()) {
			const auto name = m_readModel->item(row, 0)->text();
			const auto unit = m_readModel->item(row, 1)->text();
			const auto deviceClass = m_readModel->item(row, 2)->text();
			const auto id = m_readModel->item(row, 3)->text();
			const auto uniqueId = m_readModel->item(row, 4)->text();
			const auto scaleFactor = m_readModel->item(row, 5)->text().toDouble();
			const auto registerAddress = m_readModel->item(row, 6)->text().toInt();
			const auto dataType = m_readModel->item(row, 7)->text();
		
			EditDialog edit(name, unit, deviceClass, id, uniqueId, scaleFactor, registerAddress, dataType);
            if (edit.exec() != QMessageBox::Accepted) {
				qInfo() << "Dialog declined";
				return;
            }

			auto data = edit.data();

            setRow(data, index);
		}
	})->setEnabled(index.isValid());

    contextMenu.addSeparator();

    contextMenu.addAction("Delete", this, [this, index]() {
		int row = index.row();
		if (row >= 0 && row < m_readModel->rowCount()) {
            QMessageBox::StandardButton reply;
            reply = QMessageBox::warning(
                m_ui->readValue,
                "Confirm Deletion",
                "Are you sure you want to delete this row?",
                QMessageBox::Yes | QMessageBox::No
            );

            if (reply == QMessageBox::Yes) {
                m_readModel->removeRow(row);
            }
		}
	})->setEnabled(index.isValid());

	contextMenu.addSeparator();

    contextMenu.addAction("Read", this, [this, index]() {
        requestRead(QSet<QString>() << index.sibling(index.row(), 4).data().toString());
    })->setEnabled(index.isValid());

    // Show the menu
    contextMenu.exec(m_ui->readValue->viewport()->mapToGlobal(pos));
}

void MainWindow::initActions(){
    m_ui->actionConnect->setEnabled(true);
    m_ui->actionDisconnect->setEnabled(false);
    m_ui->actionExit->setEnabled(true);
    m_ui->actionOptions->setEnabled(true);

    connect(m_ui->connectButton, &QPushButton::clicked,
            this, &MainWindow::onConnectButtonClicked);
    connect(m_ui->actionConnect, &QAction::triggered,
            this, &MainWindow::onConnectButtonClicked);
    connect(m_ui->actionDisconnect, &QAction::triggered,
            this, &MainWindow::onDisconnectButtonClicked);
    connect(m_ui->disconnectButton, &QPushButton::clicked,
        this, &MainWindow::onDisconnectButtonClicked);
    connect(m_ui->readButton, &QPushButton::clicked,
            this, &MainWindow::onReadButtonClicked);
    connect(m_ui->writeButton, &QPushButton::clicked,
            this, &MainWindow::onWriteButtonClicked);
    connect(m_ui->readWriteButton, &QPushButton::clicked,
            this, &MainWindow::onReadWriteButtonClicked);
    connect(m_ui->connectType, &QComboBox::currentIndexChanged,
            this, &MainWindow::onConnectTypeChanged);
    connect(m_ui->actionOpen, &QAction::triggered, 
            this, &MainWindow::openMap);

	connect(m_ui->validateButton, &QPushButton::clicked,
		this, &MainWindow::validateMap);

    connect(m_ui->actionAbout_Qt, &QAction::triggered, []() {
        QtSystemInfoDialog info;
		info.exec();
    });

    connect(m_ui->actionManual, &QAction::triggered, []() {
        ManualDialog man;
        man.exec();
    });

    connect(m_ui->actionAbout, &QAction::triggered, []() {
        AboutDialog about;
        about.exec();
    });

    //connect(m_ui->writeTable, &QComboBox::currentIndexChanged,
    //        this, &MainWindow::onWriteTableChanged);

    connect(m_ui->actionExit, &QAction::triggered, this, &QMainWindow::close);
    connect(m_ui->actionOptions, &QAction::triggered, m_settingsDialog, &QDialog::show);

    m_ui->readValue->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_ui->readValue, &QTableView::customContextMenuRequested, this, &MainWindow::readValueContextMenuRequested);
	/*
    connect(m_ui->readValue, &QTableView::doubleClicked, this, [this](const QModelIndex& index) {
		if (index.isValid()) {
			int row = index.row();
			if (row >= 0 && row < m_readModel->rowCount()) {
				//auto item = m_readModel->item(row, 0);
				//qDebug() << "Double clicked on item:" << item->text();
			}
		}
    });
    */

	connect(m_ui->actionSave, &QAction::triggered, this, [this]() {
		if (m_mapPath.isEmpty()) {
			saveMapAs();
		} else {
			saveMap();
		}
	});

    connect(m_ui->actionSave_as, &QAction::triggered, this, [this]() {
        saveMapAs();    
    });

	connect(m_ui->resetButton, &QPushButton::clicked, this, &MainWindow::reset);

	connect(m_ui->actionToggle_Hex, &QAction::triggered, this, [this]() {
		m_spinBoxDelegate->setHex(!m_spinBoxDelegate->isHex());
		m_ui->readValue->viewport()->update();
	});
}

void MainWindow::setPath(const QString& path) {
	qDebug() << "MainWindow::setPath(const QString& path)";
	m_mapPath = path;
}

QString MainWindow::path() const {
    return m_mapPath;
}

void MainWindow::onConnectTypeChanged(int index){
	qDebug() << "MainWindow::onConnectTypeChanged(int index)";

    //! [create_client_0]
    auto type = static_cast<ModbusConnection>(index);
    if (type == Serial) {
        #if QT_CONFIG(modbus_serialport)
        m_ui->portEdit->setEditable(false);
        m_ui->portEdit->clear();
        m_ui->portEdit->addItems(serialportNameList());
        #endif
    } else if (type == Tcp) {
        m_ui->portEdit->clear();
        //const QUrl currentUrl = QUrl::fromUserInput(m_ui->portEdit->currentText());
        m_ui->portEdit->setEditable(true);
        m_ui->portEdit->setInsertPolicy(QComboBox::InsertAtCurrent);
        m_ui->portEdit->setSizeAdjustPolicy(QComboBox::AdjustToContents);
        m_ui->portEdit->setMinimumWidth(m_ui->portEdit->minimumSizeHint().width() + 50);
        // Check if we already have <ip address>:<port>
        //if (currentUrl.port() <= 0) {
        m_ui->portEdit->addItem(QLatin1String("127.0.0.1:50200"));
        //}
    }
    //! [create_client_0]
}

QTextEdit* MainWindow::logView() const {
    return m_ui->logView;
}

QJsonArray MainWindow::map() const {
	QJsonArray ret;
	for (int i = 0; i < m_readModel->rowCount(); ++i) {
		QJsonObject obj;
		for (int j = 0; j < m_readModel->columnCount()-1; ++j) {
            switch (j) { 
                case 5:
                    obj.insert(m_readModel->horizontalHeaderItem(j)->text(), m_readModel->item(i, j)->text().toDouble());
                    break;
                case 6:
					obj.insert(m_readModel->horizontalHeaderItem(j)->text(), m_readModel->item(i, j)->text().toInt());
					break;
                default:
                    obj.insert(m_readModel->horizontalHeaderItem(j)->text(), m_readModel->item(i, j)->text());
            }
			
		}
		ret.append(obj);
	}

	return ret;
}

void MainWindow::createStatusWidget() {
	qDebug() << "MainWindow::createStatusWidget()";
    m_connectionIndicator = new ConnectionIndicator();
    m_statusLabel = new QLabel("Disconnected");

    // Create a widget to hold the indicator and label horizontally
    QWidget* statusWidget = new QWidget();
    QHBoxLayout* layout = new QHBoxLayout();
	statusWidget->setLayout(layout);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_statusLabel);
    layout->addWidget(m_connectionIndicator);
    m_statusLabel->setContentsMargins(0, 0, 0, 4);
	
	// Set the status widget in the status bar
	statusBar()->addPermanentWidget(statusWidget);
	statusBar()->setSizeGripEnabled(false);
	statusBar()->setStyleSheet("QStatusBar::item { border: 0px; }");
	statusBar()->setContentsMargins(0, 0, 0, 0);
}

std::optional<QJsonObject> MainWindow::definition() const {
	qDebug() << "MainWindow::definition()";
    QJsonObject setts = m_settingsDialog->settings().toJson();
    setts["server_address"] = m_ui->serverEdit->value();
    qDebug() << "Settings: " << setts;

    QJsonArray arr = map();
    qDebug() << "Map: " << arr;
    if (arr.size() == 0) {
        qDebug() << "Map is empty";
        return std::nullopt;
    }

    QJsonObject def;
    def["settings"] = setts;
    def["map"] = arr;

    def["manufacturer"] = m_ui->manufacturer->text();
    def["model"] = m_ui->model->text();
    def["type"] = "modbus";

    return def;
}

void MainWindow::onDisconnectButtonClicked() {
	qDebug() << "MainWindow::onDisconnectButtonClicked()";
    if (m_inverter != nullptr) {
        m_inverter->disconnectDevice();
        m_inverter->deleteLater();
		m_inverter = nullptr;
    }
}

void MainWindow::onConnectButtonClicked(){
	qDebug() << "MainWindow::onConnectButtonClicked()";
    
    statusBar()->clearMessage();

    onDisconnectButtonClicked();

	QString device = m_ui->portEdit->currentText();
    if (m_ui->connectType->currentText().toLower() == "tcp") {
        device = "tcp://" + device;
	} 

    m_settings = InverterSettings(device, m_ui->manufacturer->text(), m_ui->model->text(), "inverter");
    auto def = definition();

    if (def.has_value() == false) {
		qDebug() << "Failed to get definition";
		QMessageBox::critical(this, "Error", "Failed to get definition");
		return;
    }

	Inverter* inv = new ModbusInverter(m_settings, def.value());
    
	if (inv == nullptr) {
		qDebug() << "Failed to initialize inverter";
		QMessageBox::critical(this, "Error", "Failed to initialize inverter");
		return;
	}

	m_inverter = inv;

	connect(m_inverter, &Inverter::error, this, &MainWindow::errorOccurred);
	connect(m_inverter, &Inverter::connected, this, &MainWindow::onModbusStateChanged);
	connect(m_inverter, &Inverter::disconnected, this, &MainWindow::onModbusStateChanged);
    connect(m_inverter, &Inverter::reportReady, this, &MainWindow::reportReady);
	connect(m_inverter, &Inverter::sensorUpdated, this, &MainWindow::sensorUpdated);

    if (inv->connectDevice() == false) {
        qDebug() << "Failed to connect device";
        QMessageBox::critical(this, "Error", "Failed to connect device");
        return;
    }
}

void MainWindow::setRowStatus(int row, const StatusColorDelegate::Status& status) {
    if (row >= m_readModel->rowCount()) {
		qDebug() << "Row out of range";
		return;
    }

    for (int i = 0; i < m_readModel->columnCount(); ++i) {
		m_readModel->setData(m_readModel->index(row, i), status, Qt::UserRole);
    }
}

void MainWindow::sensorUpdated(const Sensor& sensor, const QVariant& value) {
	qDebug() << "Sensor updated:" << sensor.name() << value;

    if (m_progress != nullptr) {
		m_progress->setValue(m_progress->value() + 1);
    } else {
		qDebug() << "m_progress is null, operation cancelled";
        m_ops.clear();
        return;
    }

    if (m_readModel == nullptr) {
		qDebug() << "m_readModel is null";
        return;
    }

    for (int i = 0; i < m_readModel->rowCount(); ++i) {
        if (m_readModel->item(i, 4)->text() == sensor.uniqueId()) {
            m_readModel->setData(m_readModel->index(i, 8), value);

		    setRowStatus(i, (value.typeId() == QMetaType::QString) ? StatusColorDelegate::Status::Error : StatusColorDelegate::Status::Success);

            break;
        }
    }

    if (m_progress != nullptr && m_ops.size() == 0) {
		qDebug() << "Operation completed";
		m_progress->hide();
		m_progress->deleteLater();
		m_progress = nullptr;
    } else {
		qDebug() << "Operation not completed" << m_ops.size();
		QString op = *(m_ops.begin());
		m_ops.remove(op);

		m_inverter->readById(op);
    }
}

void MainWindow::validateMap() {
	qDebug() << "Validating map";
    QList cols = {0, 3, 4, 6};
    QHash<int, QHash<QString, QList<int>>> dups;

	for (const auto &col : cols) {
		const auto tmp = findDuplicatesInColumn(col);
        if (tmp.isEmpty()) {
            continue;
        }

		dups[col] = tmp;
	}
	if (dups.isEmpty()) {
		qDebug() << "No duplicates found";
		QMessageBox::information(this, "Validation", "No duplicates found");
		return;
	}
	QStringList messages;
	for (const auto& col : dups.keys()) {
		const auto tmp = dups[col];
		for (const auto& key : tmp.keys()) {
			if (tmp[key].size() > 1) {
				QStringList rows;
				for (const auto& row : tmp[key]) {
					rows << QString::number(row);
				}
				messages << QString("Duplicate value '%1' found in column %2 at rows: %3").arg(key).arg(col).arg(rows.join(", "));
			}
		}
	}
	QMessageBox::warning(this, "Validation", messages.join("\n"));
}

QHash<QString, QList<int>> MainWindow::findDuplicatesInColumn(int column) const {
    QHash<QString, QList<int>> valueToRows;

    int rowCount = m_readModel->rowCount();
    for (int row = 0; row < rowCount; ++row) {
        QModelIndex index = m_readModel->index(row, column);
        QString value = m_readModel->data(index).toString();
        valueToRows[value].append(row);
    }

    // Report duplicates
    //for (auto it = valueToRows.constBegin(); it != valueToRows.constEnd(); ++it) {
    //    if (it.value().size() > 1) {
    //        qDebug() << "Duplicate value:" << it.key() << "found in rows:" << it.value();
    //    }
    //}

	return valueToRows;
}

void MainWindow::onModbusStateChanged() {
    bool connected = m_inverter->isConnected();
    m_ui->actionConnect->setEnabled(!connected);
	m_ui->connectButton->setEnabled(!connected);
    m_ui->actionDisconnect->setEnabled(connected);
	m_ui->disconnectButton->setEnabled(connected);
	m_ui->testButton->setEnabled(connected);

    m_ui->connectType->setEnabled(!connected);
    m_ui->portEdit->setEnabled(!connected);
    m_ui->serverEdit->setEnabled(!connected);

	m_connectionIndicator->setState(connected ? ConnectionIndicator::Connected : ConnectionIndicator::Disconnected);
	m_statusLabel->setText(connected ? tr("Connected") : tr("Disconnected"));
}

void MainWindow::onReadButtonClicked(){
    requestRead(uidsFromModel());
}

void MainWindow::requestRead(const QSet<QString>& uids) {
    qDebug() << "MainWindow::requestRead" << uids.size();

    if (m_inverter == nullptr) {
        qDebug() << "Inverter not initialized";
        QMessageBox::critical(this, tr("Error"), tr("Inverter not initialized"));
        return;
    }

    m_progress = new QProgressDialog("Operation in progress...", "Cancel", 0, 100, this);
    m_progress->setWindowModality(Qt::WindowModal);

    QObject::connect(m_progress, &QProgressDialog::canceled, this, [this]() {
        //m_inverter->cancelOperation();
        qDebug() << "Operation canceled";
        m_progress->hide();
        m_progress->deleteLater();
        m_progress = nullptr;
    });

    m_progress->setWindowTitle("Processing");
    m_progress->setAutoClose(true);
    m_progress->setAutoReset(true);
    m_progress->setMaximum(m_inverter->sensors().size());
    m_progress->setValue(0);
    // Connect the cancel button
    //connect(progressDialog, &QProgressDialog::canceled, this, &MainWindow::cancelOperation);

    // Reset counter and start timer
    //counter = 0;
    m_progress->show();
    m_ops = uids;
    QString op = *(m_ops.begin());
    m_ops.remove(op);
    m_inverter->readById(op);
}

QSet<QString> MainWindow::uidsFromModel() const {
	QSet<QString> uids;
	for (int i = 0; i < m_readModel->rowCount(); ++i) {
		uids.insert(m_readModel->item(i, 4)->text());
	}
	return uids;
}

void MainWindow::reset() {
    for (int i = 0; i < m_readModel->rowCount(); ++i) {
        setRowStatus(i, StatusColorDelegate::Status::Normal);
		m_readModel->setData(m_readModel->index(i, 8), QVariant());
    }
}

void MainWindow::onWriteButtonClicked(){
    /*
    if (!m_modbusDevice) {
        return;
    }

    statusBar()->clearMessage();

    //! [write_data_0]
    QModbusDataUnit writeUnit = writeRequest();
    QModbusDataUnit::RegisterType table = writeUnit.registerType();
    for (qsizetype i = 0, total = writeUnit.valueCount(); i < total; ++i) {
        const auto addr = i + writeUnit.startAddress();
        if (table == QModbusDataUnit::Coils) {
            writeUnit.setValue(i, m_writeModel->m_coils[addr]);
        } else {
            writeUnit.setValue(i, m_writeModel->m_holdingRegisters[addr]);
        }
    }

    if (auto *reply = m_modbusDevice->sendWriteRequest(writeUnit, m_ui->serverEdit->value())) {
        if (!reply->isFinished()) {
            connect(reply, &QModbusReply::finished, this, [this, reply]() {
                const auto error = reply->error();
                if (error == QModbusDevice::ProtocolError) {
                    statusBar()->showMessage(tr("Write response error: %1 (Modbus exception: 0x%2)")
                    .arg(reply->errorString()).arg(reply->rawResult().exceptionCode(), -1, 16),
                                             5000);
                } else if (error != QModbusDevice::NoError) {
                    statusBar()->showMessage(tr("Write response error: %1 (code: 0x%2)").
                    arg(reply->errorString()).arg(error, -1, 16), 5000);
                }
                reply->deleteLater();
            });
        } else {
            // broadcast replies return immediately
            reply->deleteLater();
        }
    } else {
        statusBar()->showMessage(tr("Write error: %1").arg(m_modbusDevice->errorString()), 5000);
    }
    //! [write_data_0]
    */
}

void MainWindow::onReadWriteButtonClicked(){
    /*
    if (!m_modbusDevice) {
        return;
    }

    //m_ui->readValue->clear();
    statusBar()->clearMessage();

    QModbusDataUnit writeUnit = writeRequest();
    QModbusDataUnit::RegisterType table = writeUnit.registerType();
    for (qsizetype i = 0, total = writeUnit.valueCount(); i < total; ++i) {
        const auto addr = i + writeUnit.startAddress();
        if (table == QModbusDataUnit::Coils) {
            writeUnit.setValue(i, m_writeModel->m_coils[addr]);
        } else {
            writeUnit.setValue(i, m_writeModel->m_holdingRegisters[addr]);
        }
    }

    if (auto *reply = m_modbusDevice->sendReadWriteRequest(readRequest(), writeUnit,
        m_ui->serverEdit->value())) {
        
        if (!reply->isFinished()) {
            connect(reply, &QModbusReply::finished, this, &MainWindow::onReadReady);
        } else {
            delete reply; // broadcast replies return immediately  
        }

    } else {
        statusBar()->showMessage(tr("Read error: %1").arg(m_modbusDevice->errorString()), 5000);
    }
    */
}

void MainWindow::onWriteTableChanged(int index){
    /*
    const bool coilsOrHolding = index == 0 || index == 3;
    if (coilsOrHolding) {
        m_ui->writeValueTable->setColumnHidden(1, index != 0);
        m_ui->writeValueTable->setColumnHidden(2, index != 3);
        m_ui->writeValueTable->resizeColumnToContents(0);
    }

    m_ui->readWriteButton->setEnabled(index == 3);
    m_ui->writeButton->setEnabled(coilsOrHolding);
    m_ui->writeGroupBox->setEnabled(coilsOrHolding);
    */
}

void MainWindow::saveMap() {
	QString fileName = QFileDialog::getSaveFileName(
		this,                                // Parent widget
		"Save JSON File",                    // Dialog title
		"",                                  // Default directory (empty for system default)
		"JSON Files (*.json)"                // File filter
	);

	if (fileName.isEmpty()) {
		return; // User canceled the dialog
	}

	QFile file(fileName);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
		qDebug() << "Failed to open file:" << file.errorString();
		QMessageBox::critical(this, "Error", "Failed to open file: " + file.errorString());
		return;
	}
	// Create a JSON document from the model data
	
    auto def = definition();

    if (def.has_value() == false) {
        qDebug() << "Failed to get definition";
        QMessageBox::critical(this, "Error", "Failed to get definition");
        return;
    }

    QJsonDocument jsonDoc(def.value());
	QTextStream out(&file);
	out << jsonDoc.toJson();
	file.close();
	qDebug() << "File saved successfully";
}

void MainWindow::saveMapAs() {
	QString fileName = QFileDialog::getSaveFileName(
		this,                                // Parent widget
		"Save JSON File",                    // Dialog title
		"",                                  // Default directory (empty for system default)
		"JSON Files (*.json)"                // File filter
	);
	if (fileName.isEmpty()) {
		return; // User canceled the dialog
	}
	QFile file(fileName);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
		qDebug() << "Failed to open file:" << file.errorString();
		QMessageBox::critical(this, "Error", "Failed to open file: " + file.errorString());
		return;
	}
	// Create a JSON document from the model data

	auto def = definition();

	if (def.has_value() == false) {
		qDebug() << "Failed to get definition";
		QMessageBox::critical(this, "Error", "Failed to get definition");
		return;
	}

	QJsonDocument jsonDoc(def.value());
	QTextStream out(&file);
	out << jsonDoc.toJson();
	file.close();
	qDebug() << "File saved successfully";
}