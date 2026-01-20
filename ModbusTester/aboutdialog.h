#ifndef ABOUTDIALOG_H
#define ABOUTDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTabWidget>
#include <QTextBrowser>
#include <QApplication>
#include <QDialogButtonBox>
#include <QStyle>

class AboutDialog : public QDialog {
public:
    AboutDialog(QWidget* parent = nullptr) : QDialog(parent)
    {
        setWindowTitle(tr("About MyApplication"));
        setFixedSize(550, 400);

        // Create main layout
        QVBoxLayout* mainLayout = new QVBoxLayout(this);

        // Create header layout with app icon and name
        QHBoxLayout* headerLayout = new QHBoxLayout();

        // Application icon (replace with your actual app icon)
        QLabel* iconLabel = new QLabel();
        QPixmap icon(":/icons/app-icon.png");
        if (icon.isNull()) {
            // Fallback if no icon is found
            icon = QApplication::style()->standardIcon(QStyle::SP_MessageBoxInformation).pixmap(64, 64);
        }
        iconLabel->setPixmap(icon);
        headerLayout->addWidget(iconLabel);

        // Application name and version info
        QLabel* infoLabel = new QLabel();
        infoLabel->setText(tr("<h2>MyApplication</h2>"
            "<p>Version 1.0.0</p>"
            "<p>Build date: %1</p>"
            "<p>© 2025 My Company. All rights reserved.</p>"
            "<p><a href='https://www.mycompany.com'>www.mycompany.com</a></p>")
            .arg(__DATE__));
        infoLabel->setTextFormat(Qt::RichText);
        infoLabel->setOpenExternalLinks(true);
        headerLayout->addWidget(infoLabel);
        headerLayout->addStretch();

        mainLayout->addLayout(headerLayout);

        // Create tab widget for different sections
        QTabWidget* tabWidget = new QTabWidget();

        // About tab
        QWidget* aboutTab = new QWidget();
        QVBoxLayout* aboutLayout = new QVBoxLayout(aboutTab);
        QLabel* aboutText = new QLabel(tr(
            "<p>MyApplication is a powerful tool designed to help users accomplish amazing things.</p>"
            "<p>This software provides an intuitive interface for managing your projects, tracking progress, "
            "and visualizing results in a simple yet effective manner.</p>"
            "<p>For more information or support, please visit our website or contact our support team "
            "at support@mycompany.com</p>"));
        aboutText->setWordWrap(true);
        aboutText->setTextFormat(Qt::RichText);
        aboutText->setOpenExternalLinks(true);
        aboutLayout->addWidget(aboutText);
        aboutLayout->addStretch();
        tabWidget->addTab(aboutTab, tr("About"));

        // Authors tab
        QWidget* authorsTab = new QWidget();
        QVBoxLayout* authorsLayout = new QVBoxLayout(authorsTab);
        QTextBrowser* authorsText = new QTextBrowser();
        authorsText->setHtml(tr(
            "<p><b>Development Team:</b></p>"
            "<ul>"
            "<li>John Doe - Lead Developer</li>"
            "<li>Jane Smith - UI/UX Designer</li>"
            "<li>Robert Johnson - Quality Assurance</li>"
            "<li>Lisa Brown - Documentation</li>"
            "</ul>"
            "<p><b>Special Thanks:</b></p>"
            "<ul>"
            "<li>The Qt Project</li>"
            "<li>All our beta testers</li>"
            "</ul>"));
        authorsLayout->addWidget(authorsText);
        tabWidget->addTab(authorsTab, tr("Authors"));

        // License tab
        QWidget* licenseTab = new QWidget();
        QVBoxLayout* licenseLayout = new QVBoxLayout(licenseTab);
        QTextBrowser* licenseText = new QTextBrowser();
        licenseText->setText(tr(
            "MIT License\n\n"
            "Copyright (c) 2025 My Company\n\n"
            "Permission is hereby granted, free of charge, to any person obtaining a copy "
            "of this software and associated documentation files (the \"Software\"), to deal "
            "in the Software without restriction, including without limitation the rights "
            "to use, copy, modify, merge, publish, distribute, sublicense, and/or sell "
            "copies of the Software, and to permit persons to whom the Software is "
            "furnished to do so, subject to the following conditions:\n\n"
            "The above copyright notice and this permission notice shall be included in all "
            "copies or substantial portions of the Software.\n\n"
            "THE SOFTWARE IS PROVIDED \"AS IS\", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR "
            "IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, "
            "FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE "
            "AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER "
            "LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, "
            "OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE "
            "SOFTWARE."));
        licenseLayout->addWidget(licenseText);
        tabWidget->addTab(licenseTab, tr("License"));

        mainLayout->addWidget(tabWidget);

        // Add standard buttons
        QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Close);
        connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::accept);
        mainLayout->addWidget(buttonBox);
    }
};

#endif
