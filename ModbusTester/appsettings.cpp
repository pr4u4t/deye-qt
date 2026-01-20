#include "appsettings.h"

QSettings localIniSettings() {
     // Get the application directory path
     QString appDirPath = QApplication::applicationDirPath();

     // Create the settings file path
     QString settingsFilePath = appDirPath + "/modbustester.ini";

     // Create and return settings object that uses the INI file
     return QSettings(settingsFilePath, QSettings::IniFormat);
}