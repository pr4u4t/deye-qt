// Copyright (C) 2017 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QModbusDataUnit>
#include <QStandardItemModel>
#include <QJsonArray>
#include <QTextEdit>
#include <QLabel>
#include <QStatusBar>
#include <QProgressDialog>
#include <QSettings>

#include "connectionindicator.h"
#include "aboutdialog.h"
#include "qtsysteminformation.h"
#include "editdialog.h"
#include "styledrenderer.h"
#include "intspinboxrenderer.h"
#include "recentfiles.h"

#include <modbusinverter.h>

QT_BEGIN_NAMESPACE

class QModbusClient;

namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE

class SettingsDialog;
class WriteRegisterModel;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    
    ~MainWindow();
    
    QTextEdit* logView() const;

	MainWindow& operator<<(const QString& msg) {
		statusBar()->showMessage(msg, 5000);
		return *this;
    }

protected:

	void saveSettings(QSettings& settings) const;

	void restoreSettings(QSettings& settings);

    void closeEvent(QCloseEvent* event) override;

    QJsonArray map() const;

    bool beforeAddRow(const EditDialog::Data& data) const;

	void setRow(const EditDialog::Data& data, const QModelIndex& idx);

    void setPath(const QString& path);

    QString path() const;

    void requestRead(const QSet<QString>& uids);

private slots:
    void onConnectButtonClicked();

	void onDisconnectButtonClicked();

    void onModbusStateChanged();

    void onReadButtonClicked();

    void onWriteButtonClicked();
    
    void onReadWriteButtonClicked();

    void onConnectTypeChanged(int);
    
    void onWriteTableChanged(int);

    void openMap();

	void reportReady(const QJsonObject& report);

    void readValueContextMenuRequested(const QPoint& pos);

	void errorOccurred(const QString& error);

    void saveMap();

    void saveMapAs();

	void sensorUpdated(const Sensor& sensor, const QVariant& value);

	void validateMap();

    void reset();

private:
    QHash<QString, QList<int>> findDuplicatesInColumn(int column) const;

    void setRowStatus(int row, const StatusColorDelegate::Status& status);

    void createStatusWidget();

    void initActions();

    std::optional<QList<QStandardItem*>> rowFromJsonObject(const QJsonObject& object) const;

    bool isKeyIntValue(const QJsonObject& jsonObj, const QString& key) const;

    QStringList serialportNameList() const;

    std::optional<QJsonObject> definition() const;

    QSet<QString> uidsFromModel() const;

    Ui::MainWindow* m_ui = nullptr;
    SettingsDialog* m_settingsDialog = nullptr;
    WriteRegisterModel* m_writeModel = nullptr;
    QStandardItemModel* m_readModel = nullptr;
    Inverter* m_inverter = nullptr;
    QJsonObject m_def;
	InverterSettings m_settings;
	ConnectionIndicator* m_connectionIndicator = nullptr;
	QLabel* m_statusLabel = nullptr;
    QString m_mapPath;
	QProgressDialog* m_progress = nullptr;
    QSet<QString> m_ops;
	IntegerSpinBoxDelegate* m_spinBoxDelegate = nullptr;
	RecentFilesList<QString> m_recentFiles;
};

#endif // MAINWINDOW_H
