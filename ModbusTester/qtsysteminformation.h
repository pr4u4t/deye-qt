#ifndef QTSYSTEMINFORMATION_H
#define QTSYSTEMINFORMATION_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTabWidget>
#include <QTextBrowser>
#include <QApplication>
#include <QDialogButtonBox>
#include <QStyle>
#include <QPixmap>
#include <QStyleFactory>
#include <QLibraryInfo>
#include <QPushButton>
#include <QTextEdit>
#include <QTextStream>
#include <QScreen>
#include <QStandardPaths>
#include <QProcess>
#include <QFile>

class QtSystemInfoDialog : public QDialog {

public:
    QtSystemInfoDialog(QWidget* parent = nullptr) : QDialog(parent)
    {
        setWindowTitle(tr("Qt and System Information"));
        setMinimumSize(600, 500);

        // Create main layout
        QVBoxLayout* mainLayout = new QVBoxLayout(this);

        // Create tab widget for different sections
        QTabWidget* tabWidget = new QTabWidget();

        // Qt Information tab
        tabWidget->addTab(createQtInfoTab(), tr("Qt Information"));

        // System Information tab
        tabWidget->addTab(createSystemInfoTab(), tr("System Information"));

        // Environment Variables tab
        tabWidget->addTab(createEnvironmentTab(), tr("Environment"));

        mainLayout->addWidget(tabWidget);

        // Add buttons
        QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Close);
        QPushButton* aboutQtButton = new QPushButton(tr("About Qt"));
        buttonBox->addButton(aboutQtButton, QDialogButtonBox::ActionRole);

        connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::accept);
        connect(aboutQtButton, &QPushButton::clicked, qApp, &QApplication::aboutQt);

        mainLayout->addWidget(buttonBox);
    }

private:
    QWidget* createQtInfoTab()
    {
        QWidget* tab = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(tab);

        QTextBrowser* textBrowser = new QTextBrowser();

        // Get Qt version information
        QString qtVersion = qVersion();                              // Runtime version
        QString qtBuildVersion = QT_VERSION_STR;                     // Build version
        QString qtBuildDate = QLibraryInfo::build();                 // Build date

        // Get Qt installation paths
        QString qtPrefix = QLibraryInfo::path(QLibraryInfo::PrefixPath);
        QString qtLibraries = QLibraryInfo::path(QLibraryInfo::LibrariesPath);
        QString qtPlugins = QLibraryInfo::path(QLibraryInfo::PluginsPath);
        QString qtBinaries = QLibraryInfo::path(QLibraryInfo::BinariesPath);
        QString qtData = QLibraryInfo::path(QLibraryInfo::DataPath);
        QString qtTranslations = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
        QString qtSettings = QLibraryInfo::path(QLibraryInfo::SettingsPath);
        QString qtExamples = QLibraryInfo::path(QLibraryInfo::ExamplesPath);

        // Available styles
        QStringList styles = QStyleFactory::keys();
        QString currentStyle = QApplication::style()->objectName();

        QString qtInfo = tr(
            "<h2>Qt Information</h2>"
            "<p><b>Qt Runtime Version:</b> %1</p>"
            "<p><b>Qt Build Version:</b> %2</p>"
            "<p><b>Qt Build Date:</b> %3</p>"

            "<h3>Qt Paths</h3>"
            "<p><b>Prefix Path:</b> %4</p>"
            "<p><b>Libraries Path:</b> %5</p>"
            "<p><b>Plugins Path:</b> %6</p>"
            "<p><b>Binaries Path:</b> %7</p>"
            "<p><b>Data Path:</b> %8</p>"
            "<p><b>Translations Path:</b> %9</p>"
            "<p><b>Settings Path:</b> %10</p>"
            "<p><b>Examples Path:</b> %11</p>"

            "<h3>Qt Styles</h3>"
            "<p><b>Current Style:</b> %12</p>"
            "<p><b>Available Styles:</b> %13</p>"

            "<p><br><br><small>Qt is a registered trademark of The Qt Company Ltd. and/or its subsidiaries.</small></p>"
            "<p><a href='https://www.qt.io'>Visit Qt Website</a></p>"
        ).arg(qtVersion)
            .arg(qtBuildVersion)
            .arg(qtBuildDate)
            .arg(qtPrefix)
            .arg(qtLibraries)
            .arg(qtPlugins)
            .arg(qtBinaries)
            .arg(qtData)
            .arg(qtTranslations)
            .arg(qtSettings)
            .arg(qtExamples)
            .arg(currentStyle)
            .arg(styles.join(", "));

        textBrowser->setHtml(qtInfo);
        textBrowser->setOpenExternalLinks(true);
        layout->addWidget(textBrowser);

        // Add Qt logo
        QHBoxLayout* logoLayout = new QHBoxLayout();
        logoLayout->addStretch();

        QLabel* qtLogoLabel = new QLabel();
        QPixmap qtLogo(":/qt-project.org/qmessagebox/images/qtlogo-64.png");
        if (qtLogo.isNull()) {
            // Fallback if Qt logo isn't found in resources
            qtLogoLabel->setText(tr("<h3 style='color:#41CD52'>Powered by Qt</h3>"));
            qtLogoLabel->setTextFormat(Qt::RichText);
        }
        else {
            qtLogoLabel->setPixmap(qtLogo);
        }
        logoLayout->addWidget(qtLogoLabel);
        layout->addLayout(logoLayout);

        return tab;
    }

    QWidget* createSystemInfoTab()
    {
        QWidget* tab = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(tab);

        QTextBrowser* textBrowser = new QTextBrowser();

        // Get system information
        QString osName = QSysInfo::prettyProductName();
        QString productType = QSysInfo::productType();
        QString productVersion = QSysInfo::productVersion();
        QString kernelType = QSysInfo::kernelType();
        QString kernelVersion = QSysInfo::kernelVersion();
        QString cpuArchitecture = QSysInfo::currentCpuArchitecture();
        QString buildCpuArchitecture = QSysInfo::buildCpuArchitecture();
        QString hostName = QSysInfo::machineHostName();

        // Screen/display information
        QScreen* primaryScreen = QApplication::primaryScreen();
        QString screenInfo;
        if (primaryScreen) {
            QRect screenGeometry = primaryScreen->geometry();
            qreal dpiX = primaryScreen->physicalDotsPerInchX();
            qreal dpiY = primaryScreen->physicalDotsPerInchY();
            qreal scaleFactor = primaryScreen->devicePixelRatio();

            screenInfo = tr("<p><b>Primary Screen:</b> %1 x %2</p>"
                "<p><b>DPI:</b> %3 x %4</p>"
                "<p><b>Scale Factor:</b> %5</p>")
                .arg(screenGeometry.width())
                .arg(screenGeometry.height())
                .arg(dpiX)
                .arg(dpiY)
                .arg(scaleFactor);
        }

        // Application information
        QString appDirPath = QApplication::applicationDirPath();
        QString appFilePath = QApplication::applicationFilePath();

        // Memory information (platform-specific)
        QString memoryInfo = getMemoryInfo();

        QString systemInfo = tr(
            "<h2>System Information</h2>"
            "<p><b>OS Name:</b> %1</p>"
            "<p><b>Product Type:</b> %2</p>"
            "<p><b>Product Version:</b> %3</p>"
            "<p><b>Kernel Type:</b> %4</p>"
            "<p><b>Kernel Version:</b> %5</p>"
            "<p><b>CPU Architecture:</b> %6</p>"
            "<p><b>Build Architecture:</b> %7</p>"
            "<p><b>Host Name:</b> %8</p>"

            "<h3>Display Information</h3>"
            "%9"

            "<h3>Memory Information</h3>"
            "%10"

            "<h3>Application Paths</h3>"
            "<p><b>Application Directory:</b> %11</p>"
            "<p><b>Application File:</b> %12</p>"
        ).arg(osName)
            .arg(productType)
            .arg(productVersion)
            .arg(kernelType)
            .arg(kernelVersion)
            .arg(cpuArchitecture)
            .arg(buildCpuArchitecture)
            .arg(hostName)
            .arg(screenInfo)
            .arg(memoryInfo)
            .arg(appDirPath)
            .arg(appFilePath);

        textBrowser->setHtml(systemInfo);
        layout->addWidget(textBrowser);

        return tab;
    }

    QWidget* createEnvironmentTab()
    {
        QWidget* tab = new QWidget();
        QVBoxLayout* layout = new QVBoxLayout(tab);

        QTextBrowser* textBrowser = new QTextBrowser();

        // Standard paths
        QString standardPaths;
        standardPaths += tr("<p><b>Documents:</b> %1</p>").arg(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
        standardPaths += tr("<p><b>Desktop:</b> %1</p>").arg(QStandardPaths::writableLocation(QStandardPaths::DesktopLocation));
        standardPaths += tr("<p><b>AppData:</b> %1</p>").arg(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
        standardPaths += tr("<p><b>Cache:</b> %1</p>").arg(QStandardPaths::writableLocation(QStandardPaths::CacheLocation));
        standardPaths += tr("<p><b>Temp:</b> %1</p>").arg(QStandardPaths::writableLocation(QStandardPaths::TempLocation));
        standardPaths += tr("<p><b>Home:</b> %1</p>").arg(QStandardPaths::writableLocation(QStandardPaths::HomeLocation));

        // Environment variables
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        QStringList envKeys = env.keys();
        envKeys.sort();

        QString envVars;
        foreach(const QString & key, envKeys) {
            envVars += tr("<tr><td><b>%1</b></td><td>%2</td></tr>")
                .arg(key)
                .arg(env.value(key));
        }

        QString envInfo = tr(
            "<h2>Environment Information</h2>"

            "<h3>Standard Paths</h3>"
            "%1"

            "<h3>Environment Variables</h3>"
            "<table border='0' cellspacing='2'>"
            "%2"
            "</table>"
        ).arg(standardPaths)
            .arg(envVars);

        textBrowser->setHtml(envInfo);
        layout->addWidget(textBrowser);

        return tab;
    }

    QString getMemoryInfo()
    {
        // Try to get memory information based on platform
#if defined(Q_OS_LINUX)
        // Read from /proc/meminfo on Linux
        QFile file("/proc/meminfo");
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream stream(&file);
            QString memInfo;
            QString line;
            while (stream.readLineInto(&line, 1024)) {
                if (line.startsWith("MemTotal:") ||
                    line.startsWith("MemFree:") ||
                    line.startsWith("MemAvailable:") ||
                    line.startsWith("SwapTotal:") ||
                    line.startsWith("SwapFree:")) {
                    memInfo += "<p><b>" + line.simplified() + "</b></p>";
                }
            }
            file.close();
            return memInfo;
        }
#elif defined(Q_OS_WIN)
        // Try using Windows Management Instrumentation command-line
        QProcess process;
        process.start("wmic", QStringList() << "OS" << "get" << "FreePhysicalMemory,TotalVisibleMemorySize");
        if (process.waitForFinished(3000)) {
            QString output = process.readAllStandardOutput();
            QStringList lines = output.split('\n', Qt::SkipEmptyParts );
            if (lines.size() >= 2) {
                QStringList values = lines[1].simplified().split(' ', Qt::SkipEmptyParts);
                if (values.size() >= 2) {
                    return tr("<p><b>Free Physical Memory:</b> %1 KB</p>"
                        "<p><b>Total Visible Memory:</b> %2 KB</p>")
                        .arg(values[0])
                        .arg(values[1]);
                }
            }
        }
#elif defined(Q_OS_MACOS)
        // Try using system_profiler on macOS
        QProcess process;
        process.start("system_profiler", QStringList() << "SPHardwareDataType");
        if (process.waitForFinished(3000)) {
            QString output = process.readAllStandardOutput();
            QStringList lines = output.split('\n', QString::SkipEmptyParts);
            QString memInfo;
            foreach(const QString & line, lines) {
                if (line.contains("Memory:")) {
                    memInfo += "<p><b>" + line.simplified() + "</b></p>";
                }
            }
            return memInfo;
        }
#endif
        return tr("<p>Memory information not available.</p>");
    }
};

#endif // QTSYSTEMINFORMATION_H
