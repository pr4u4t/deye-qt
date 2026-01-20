#ifndef MANUALDIALOG_H
#define MANUALDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QTextBrowser>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QFile>
#include <QTextStream>
#include <QApplication>
#include <QTabWidget>
#include <QSplitter>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QLabel>
#include <QFont>
#include <QFontDatabase>
#include <QTextDocument>
#include <QRegularExpression>
#include <QRegExp>
#include <QLineEdit>
#include <QTimer>
#include <QPrinter>
#include <QPrintDialog>

// This class handles basic Markdown to HTML conversion
class SimpleMarkdownConverter {
public:
    static QString markdownToHtml(const QString& markdown) {
        // Process markdown line by line
        QStringList lines = markdown.split('\n');
        QStringList htmlLines;
        bool inCodeBlock = false;
        bool inList = false;
        bool inTable = false;
        QStringList tableRows;

        for (int i = 0; i < lines.size(); ++i) {
            QString line = lines[i];

            // Handle code blocks (```)
            if (line.trimmed().startsWith("```")) {
                if (!inCodeBlock) {
                    // Start code block
                    inCodeBlock = true;
                    // Get language if specified
                    QString language = line.trimmed().mid(3).trimmed();
                    htmlLines.append("<pre><code class=\"language-" + language + "\">");
                }
                else {
                    // End code block
                    inCodeBlock = false;
                    htmlLines.append("</code></pre>");
                }
                continue;
            }

            if (inCodeBlock) {
                // Inside code block - preserve formatting and escape HTML
                htmlLines.append(line
                    .replace("&", "&amp;")
                    .replace("<", "&lt;")
                    .replace(">", "&gt;"));
                continue;
            }

            // Handle tables - detect table separator row
            if (line.trimmed().startsWith("|") && line.contains("-")) {
                bool isTableSeparator = true;
                QStringList cells = line.split('|', Qt::SkipEmptyParts);

                for (const QString& cell : cells) {
                    QString trimmed = cell.trimmed();
                    if (!trimmed.isEmpty() && !trimmed.replace("-", "").replace(":", "").isEmpty()) {
                        isTableSeparator = false;
                        break;
                    }
                }

                if (isTableSeparator && i > 0 && lines[i - 1].trimmed().startsWith("|")) {
                    inTable = true;
                    // Start table
                    htmlLines.append("<table>");

                    // Process header row
                    QString headerRow = lines[i - 1];
                    QStringList headerCells = headerRow.split('|', Qt::SkipEmptyParts);

                    htmlLines.append("<thead><tr>");
                    for (const QString& cell : headerCells) {
                        htmlLines.append("<th>" + processInlineMarkdown(cell.trimmed()) + "</th>");
                    }
                    htmlLines.append("</tr></thead>");

                    // Start table body
                    htmlLines.append("<tbody>");
                    tableRows.clear();

                    // Continue to next line
                    continue;
                }
            }

            if (line.trimmed().startsWith("|") && inTable == false) {
                continue;
            }

            // Handle table rows
            if (inTable) {
                if (line.trimmed().startsWith("|")) {
                    QStringList cells = line.split('|', Qt::SkipEmptyParts);

                    htmlLines.append("<tr>");
                    for (const QString& cell : cells) {
                        htmlLines.append("<td>" + processInlineMarkdown(cell.trimmed()) + "</td>");
                    }
                    htmlLines.append("</tr>");
                } else {
                    // End of table
                    htmlLines.append("</tbody></table>");
                    inTable = false;

                    // Process this line normally (it's not part of the table)
                    --i; // Step back to process this line again
                }
                continue;
            }

            // Handle headings (# Heading)
            if (line.trimmed().startsWith('#')) {
                int level = 0;
                while (level < line.length() && line[level] == '#') {
                    level++;
                }

                if (level >= 1 && level <= 6 && (level == line.length() || line[level] == ' ')) {
                    QString heading = line.mid(level).trimmed();
                    QString headingId = heading.toLower()
                        .replace(' ', '-')
                        .replace(QRegularExpression("[^a-z0-9\\-]"), "");
                    htmlLines.append(QString("<h%1 id=\"%2\">%3</h%1>")
                        .arg(level)
                        .arg(headingId)
                        .arg(heading));
                    continue;
                }
            }

            // Handle horizontal rule (---, ***, ___)
            if (line.trimmed().replace(' ', "").replace('-', "").isEmpty() &&
                line.trimmed().count('-') >= 3) {
                htmlLines.append("<hr>");
                continue;
            }

            // Handle lists
            if (line.trimmed().startsWith("- ") || line.trimmed().startsWith("* ")) {
                if (!inList) {
                    htmlLines.append("<ul>");
                    inList = true;
                }
                QString listItem = line.trimmed().mid(2);
                htmlLines.append("<li>" + processInlineMarkdown(listItem) + "</li>");

                // Check if list continues
                if (i == lines.size() - 1 ||
                    !(lines[i + 1].trimmed().startsWith("- ") || lines[i + 1].trimmed().startsWith("* "))) {
                    htmlLines.append("</ul>");
                    inList = false;
                }
                continue;
            }

            // Handle numbered lists
            QRegExp numberedListRegex("^\\d+\\.\\s");
            if (numberedListRegex.indexIn(line.trimmed()) == 0) {
                if (!inList) {
                    htmlLines.append("<ol>");
                    inList = true;
                }
                QString listItem = line.trimmed().mid(line.indexOf('.') + 1).trimmed();
                htmlLines.append("<li>" + processInlineMarkdown(listItem) + "</li>");

                // Check if list continues
                if (i == lines.size() - 1 || numberedListRegex.indexIn(lines[i + 1].trimmed()) != 0) {
                    htmlLines.append("</ol>");
                    inList = false;
                }
                continue;
            }

            // Handle blockquotes
            if (line.trimmed().startsWith("> ")) {
                QString quote = line.trimmed().mid(2);
                htmlLines.append("<blockquote>" + processInlineMarkdown(quote) + "</blockquote>");
                continue;
            }

            // Handle paragraphs
            if (line.trimmed().isEmpty()) {
                htmlLines.append("<p></p>");
            } else {
                htmlLines.append("<p>" + processInlineMarkdown(line) + "</p>");
            }
        }

        // Make sure to close any open structures
        if (inList) {
            htmlLines.append(inList ? "</ul>" : "");
        }

        if (inTable) {
            htmlLines.append("</tbody></table>");
        }

        return htmlLines.join("\n");
    }

private:
    static QString processInlineMarkdown(const QString& text) {
        QString processed = text;

        // Handle bold text (**bold** or __bold__)
        QRegularExpression boldRegex("(\\*\\*|__)(.*?)\\1");
        boldRegex.setPatternOptions(QRegularExpression::DotMatchesEverythingOption); // Optional: Handle multiline

        QRegularExpressionMatchIterator it = boldRegex.globalMatch(processed);
        int pos = 0; // Track position shifts due to replacements

        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();
            int startPos = match.capturedStart() + pos;
            int length = match.capturedLength();
            QString boldText = match.captured(2);

            // Replace original text with <strong>
            processed.replace(startPos, length, "<strong>" + boldText + "</strong>");

            // Update offset for subsequent matches
            pos += ("<strong>" + boldText + "</strong>").length() - length;
        }

        QRegularExpression italicRegex("(\\*|_)(.*?)\\1");
        italicRegex.setPatternOptions(QRegularExpression::DotMatchesEverythingOption); // Optional: Handle multiline

        it = italicRegex.globalMatch(processed);
        pos = 0; // Track position shifts due to replacements

        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();
            int startPos = match.capturedStart() + pos;
            int length = match.capturedLength();
            QString italicText = match.captured(2);

            // Replace original text with <em>
            processed.replace(startPos, length, "<em>" + italicText + "</em>");

            // Update offset for subsequent matches
            pos += ("<em>" + italicText + "</em>").length() - length;
        }

        // Handle code spans (`code`)
        QRegExp codeRegex("`([^`]+)`");
        codeRegex.setMinimal(true);
        pos = 0;
        while ((pos = codeRegex.indexIn(processed, pos)) != -1) {
            QString codeText = codeRegex.cap(1);
            processed.replace(pos, codeRegex.matchedLength(),
                "<code>" + codeText
                .replace("&", "&amp;")
                .replace("<", "&lt;")
                .replace(">", "&gt;") + "</code>");
            pos += QString("<code>" + codeText + "</code>").length();
        }

        // Handle links [text](url)
        QRegExp linkRegex("\\[([^\\]]+)\\]\\(([^\\)]+)\\)");
        linkRegex.setMinimal(true);
        pos = 0;
        while ((pos = linkRegex.indexIn(processed, pos)) != -1) {
            QString linkText = linkRegex.cap(1);
            QString linkUrl = linkRegex.cap(2);
            processed.replace(pos, linkRegex.matchedLength(),
                "<a href=\"" + linkUrl + "\">" + linkText + "</a>");
            pos += QString("<a href=\"" + linkUrl + "\">" + linkText + "</a>").length();
        }

        return processed;
    }
};

class ManualDialog : public QDialog
{
    Q_OBJECT

public:
    ManualDialog(QWidget* parent = nullptr) : QDialog(parent)
    {
        setWindowTitle(tr("Application Manual"));
        resize(900, 600);

        // Main layout
        QVBoxLayout* mainLayout = new QVBoxLayout(this);

        // Create splitter for contents and display
        QSplitter* splitter = new QSplitter(Qt::Horizontal);

        // Create contents tree
        m_contentsTree = new QTreeWidget();
        m_contentsTree->setHeaderLabel(tr("Contents"));
        m_contentsTree->setMinimumWidth(200);
        splitter->addWidget(m_contentsTree);

        // Create text browser for manual display
        m_textBrowser = new QTextBrowser();
        m_textBrowser->setOpenExternalLinks(true);

        // Set monospace font for code sections
        QFont monoFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        QString styleSheet = QString(
            "pre, code { font-family: \"%1\"; background-color: #f4f4f4; "
            "padding: 2px 4px; border-radius: 3px; }"
            "pre { padding: 10px; overflow-x: auto; }"
            "blockquote { background-color: #f9f9f9; border-left: 4px solid #ccc; "
            "margin: 10px 0; padding: 10px; }"
            "h1, h2 { border-bottom: 1px solid #ddd; padding-bottom: 5px; }"
            "a { color: #0366d6; text-decoration: none; }"
            "a:hover { text-decoration: underline; }"
            "table { border-collapse: collapse; width: 100%; }"
            "table, th, td { border: 1px solid #ddd; padding: 8px; }"
            "th { background-color: #f2f2f2; }"
            "tr:nth-child(even) { background-color: #f9f9f9; }"
        ).arg(monoFont.family());

        m_textBrowser->document()->setDefaultStyleSheet(styleSheet);
        splitter->addWidget(m_textBrowser);

        // Set initial splitter sizes (30% tree, 70% content)
        QList<int> sizes;
        sizes << 270 << 630;
        splitter->setSizes(sizes);

        mainLayout->addWidget(splitter);

        // Add search box for filtering (optional)
        QHBoxLayout* searchLayout = new QHBoxLayout();
        QLabel* searchLabel = new QLabel(tr("Search:"));
        m_searchEdit = new QLineEdit();
        connect(m_searchEdit, &QLineEdit::textChanged, this, &ManualDialog::searchTextChanged);
        searchLayout->addWidget(searchLabel);
        searchLayout->addWidget(m_searchEdit);
        mainLayout->addLayout(searchLayout);

        // Create button box
        QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Close);
        connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::accept);

        // Add print button
        QPushButton* printButton = new QPushButton(tr("Print..."));
        connect(printButton, &QPushButton::clicked, this, &ManualDialog::printManual);
        buttonBox->addButton(printButton, QDialogButtonBox::ActionRole);

        mainLayout->addWidget(buttonBox);

        // Connect signals
        connect(m_contentsTree, &QTreeWidget::itemClicked, this, &ManualDialog::sectionSelected);

        // Call loadManual after initialization to load default manual
        QTimer::singleShot(0, this, &ManualDialog::loadDefaultManual);
    }

    // Load manual from a string
    void loadManualFromString(const QString& markdownContent) {
        m_markdownContent = markdownContent;
        processManual();
    }

    // Load manual from a file
    bool loadManualFromFile(const QString& filePath) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            m_textBrowser->setHtml("<h1>Error</h1><p>Unable to open manual file.</p>");
            return false;
        }

        QTextStream in(&file);
        m_markdownContent = in.readAll();
        file.close();

        processManual();
        return true;
    }

private slots:
    void loadDefaultManual() {
        // Sample markdown for demo purposes
        QString sampleManual =
            "# Application Manual\n\n"
            "## Introduction\n\n"
            "Welcome to the application manual. This document will guide you through the "
            "features and functionality of our software.\n\n"
            "This manual is written in **Markdown** format and displayed directly in the application.\n\n"

            "## Getting Started\n\n"
            "### System Requirements\n\n"
            "* Operating System: Windows 10/11, macOS 10.14+, or Linux\n"
            "* Memory: 4GB RAM minimum\n"
            "* Disk Space: 500MB available\n\n"

            "### Installation\n\n"
            "1. Download the installer from our website\n"
            "2. Run the installer and follow the prompts\n"
            "3. Launch the application from your desktop or application menu\n\n"

            "## Basic Features\n\n"
            "### Main Window\n\n"
            "The main window is divided into several key areas:\n\n"
            "- **Toolbar**: Contains frequently used commands\n"
            "- **Sidebar**: Displays project structure\n"
            "- **Editor**: Main workspace for editing content\n"
            "- **Status Bar**: Shows current state and helpful information\n\n"

            "### File Operations\n\n"
            "To create a new document:\n\n"
            "1. Click `File > New` or press `Ctrl+N`\n"
            "2. Select the document type\n"
            "3. Click 'Create'\n\n"

            "---\n\n"

            "## Advanced Features\n\n"
            "### Keyboard Shortcuts\n\n"
            "| Action | Windows/Linux | macOS |\n"
            "|--------|--------------|-------|\n"
            "| New File | Ctrl+N | Cmd+N |\n"
            "| Open | Ctrl+O | Cmd+O |\n"
            "| Save | Ctrl+S | Cmd+S |\n"
            "| Print | Ctrl+P | Cmd+P |\n\n"

            "### Code Example\n\n"
            "```cpp\n"
            "#include <QApplication>\n"
            "#include <QMainWindow>\n\n"
            "int main(int argc, char *argv[]) {\n"
            "    QApplication app(argc, argv);\n"
            "    QMainWindow window;\n"
            "    window.show();\n"
            "    return app.exec();\n"
            "}\n"
            "```\n\n"

            "## Troubleshooting\n\n"
            "> **Note**: Most common issues can be resolved by restarting the application.\n\n"

            "### Common Issues\n\n"
            "If the application fails to start, check the following:\n\n"
            "1. Verify your system meets the minimum requirements\n"
            "2. Ensure no conflicting applications are running\n"
            "3. Check for updates to the application\n\n"

            "## Support\n\n"
            "For additional help, visit our [support website](https://www.example.com/support).\n\n";

        loadManualFromString(sampleManual);
    }

    void sectionSelected(QTreeWidgetItem* item, int column) {
        Q_UNUSED(column);

        // Get the anchor to scroll to
        QString anchor = item->data(0, Qt::UserRole).toString();
        if (!anchor.isEmpty()) {
            m_textBrowser->scrollToAnchor(anchor);
        }
    }

    void searchTextChanged(const QString& text) {
        if (text.isEmpty()) {
            // Reset search - show all items
            showAllTreeItems(m_contentsTree->invisibleRootItem());
            return;
        }

        // Recursive search through tree items
        searchTreeItems(m_contentsTree->invisibleRootItem(), text.toLower());
    }

    void printManual() {
        QPrinter printer;
        QPrintDialog dialog(&printer, this);
        if (dialog.exec() == QDialog::Accepted) {
            m_textBrowser->print(&printer);
        }
    }

private:
    void processManual() {
        // Convert Markdown to HTML
        QString html = SimpleMarkdownConverter::markdownToHtml(m_markdownContent);
        m_textBrowser->setHtml(html);

        // Build table of contents from headings
        buildTableOfContents(html);
    }

    void buildTableOfContents(const QString& html) {
        m_contentsTree->clear();

        QTreeWidgetItem* currentH1 = nullptr;
        QTreeWidgetItem* currentH2 = nullptr;
        QTreeWidgetItem* currentH3 = nullptr;

        QRegularExpression headerRegex("<h([1-6])[^>]*id=\"([^\"]*)\"[^>]*>(.*?)<\\/h\\1>",
            QRegularExpression::CaseInsensitiveOption |
            QRegularExpression::DotMatchesEverythingOption
        );

        QRegularExpressionMatchIterator it = headerRegex.globalMatch(html);
		
        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();

            int level = match.captured(1).toInt();
            QString id = match.captured(2);
            QString text = match.captured(3).remove(QRegularExpression("<[^>]*>")).trimmed();

            QTreeWidgetItem* item = nullptr;

            switch (level) {
                case 1:
                    currentH1 = new QTreeWidgetItem(m_contentsTree);
                    item = currentH1;
                    currentH2 = nullptr;  // Reset lower levels
                    currentH3 = nullptr;
                    break;
                case 2:
                    item = new QTreeWidgetItem(currentH1);
                    currentH2 = item;
                    currentH3 = nullptr;
                    break;
                case 3:
                    item = new QTreeWidgetItem(currentH2);
                    currentH3 = item;
                    break;
                    // Add cases for h4-h6 if needed
                default:
                    break;
                }

                if (item) {
                    item->setText(0, text);
                    item->setData(0, Qt::UserRole, id);  // Store ID for navigation
                }
            }

        /*
        // Parse HTML to find headers (h1, h2, etc.)
        QRegExp headerRegex("<h([1-6])\\s+id=\"([^\"]*)\">(.*?)</h\\1>");
        headerRegex.setMinimal(true);

        QTreeWidgetItem* currentH1 = nullptr;
        QTreeWidgetItem* currentH2 = nullptr;
        QTreeWidgetItem* currentH3 = nullptr;

        int pos = 0;
        while ((pos = headerRegex.indexIn(html, pos)) != -1) {
            int level = headerRegex.cap(1).toInt();
            QString id = headerRegex.cap(2);
            QString title = headerRegex.cap(3);

            // Remove any HTML tags from the title
            QRegularExpression htmlTagRegex("<[^>]*>");
            title.remove(htmlTagRegex);

            QTreeWidgetItem* item = new QTreeWidgetItem(QStringList() << title);
            item->setData(0, Qt::UserRole, id);

            // Add to appropriate level in the tree
            switch (level) {
            case 1:
                m_contentsTree->addTopLevelItem(item);
                currentH1 = item;
                currentH2 = nullptr;
                currentH3 = nullptr;
                break;
            case 2:
                if (currentH1) {
                    currentH1->addChild(item);
                    currentH2 = item;
                    currentH3 = nullptr;
                }
                else {
                    m_contentsTree->addTopLevelItem(item);
                    currentH2 = item;
                }
                break;
            case 3:
                if (currentH2) {
                    currentH2->addChild(item);
                    currentH3 = item;
                }
                else if (currentH1) {
                    currentH1->addChild(item);
                    currentH3 = item;
                }
                else {
                    m_contentsTree->addTopLevelItem(item);
                }
                break;
            default:
                if (currentH3) {
                    currentH3->addChild(item);
                }
                else if (currentH2) {
                    currentH2->addChild(item);
                }
                else if (currentH1) {
                    currentH1->addChild(item);
                }
                else {
                    m_contentsTree->addTopLevelItem(item);
                }
                break;
            }

            pos += headerRegex.matchedLength();
        }
        */
        // Expand all items by default
        m_contentsTree->expandAll();
    }

    bool searchTreeItems(QTreeWidgetItem* item, const QString& text) {
        if (!item) return false;

        bool childMatch = false;

        // Search children first
        for (int i = 0; i < item->childCount(); ++i) {
            bool match = searchTreeItems(item->child(i), text);
            childMatch = childMatch || match;
        }

        // Check if this item matches
        bool thisMatch = item->text(0).toLower().contains(text);

        // Show/hide based on match
        if (thisMatch || childMatch) {
            item->setHidden(false);
            return true;
        } else {
            item->setHidden(true);
            return false;
        }
    }

    void showAllTreeItems(QTreeWidgetItem* item) {
        if (!item) return;

        item->setHidden(false);

        for (int i = 0; i < item->childCount(); ++i) {
            showAllTreeItems(item->child(i));
        }
    }

private:
    QTreeWidget* m_contentsTree;
    QTextBrowser* m_textBrowser;
    QLineEdit* m_searchEdit;
    QString m_markdownContent;
};

#endif
