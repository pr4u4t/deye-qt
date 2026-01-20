#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QSettings>
#include <QApplication>

// Function to get settings object that uses an INI file in the application directory
QSettings localIniSettings();

#endif
