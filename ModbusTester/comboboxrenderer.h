#ifndef COMBOXRENDERER_H
#define COMBOXRENDERER_H

#include <QStyledItemDelegate>
#include <QPainter>
#include <QComboBox>
#include <QTableView>
#include <QApplication>

#include "styledrenderer.h"

class ComboBoxDelegate : public StatusColorDelegate {
    Q_OBJECT

public:
    ComboBoxDelegate(const QStringList& items, QObject* parent = nullptr)
        : StatusColorDelegate(parent)
        , m_items(items) {
    }

    // Custom painting
    /*
    void paint(QPainter* painter, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override
    {
        // Draw selection background if selected
        if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
            painter->setPen(option.palette.highlightedText().color());
        } else {
            painter->setPen(option.palette.text().color());
        }

        // Get the display text
        QString currentText = index.data(Qt::DisplayRole).toString();

        // Draw a combo box-like appearance
        QStyleOptionComboBox comboOption;
        comboOption.rect = option.rect;
        comboOption.state = option.state;
        comboOption.currentText = currentText;
        comboOption.editable = false;

        // Use style to draw a combo box (arrow included)
        QApplication::style()->drawComplexControl(
            QStyle::CC_ComboBox, &comboOption, painter);

        // Draw text
        QRect textRect = option.rect.adjusted(4, 0, -20, 0); // Leave space for arrow
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, currentText);
    }
    */

    // Create editor when user starts editing the cell
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override {
        Q_UNUSED(option);
        Q_UNUSED(index);

        // Create combo box with our items
        QComboBox* editor = new QComboBox(parent);
        editor->addItems(m_items);
        editor->setFrame(false);
        return editor;
    }

    // Set the editor data from the model
    void setEditorData(QWidget* editor, const QModelIndex& index) const override {
        QString value = index.model()->data(index, Qt::EditRole).toString();
        QComboBox* comboBox = static_cast<QComboBox*>(editor);

        int idx = comboBox->findText(value);
        if (idx >= 0) {
            comboBox->setCurrentIndex(idx);
        }
    }

    // Set the model data from the editor
    void setModelData(QWidget* editor, QAbstractItemModel* model,
        const QModelIndex& index) const override {
        QComboBox* comboBox = static_cast<QComboBox*>(editor);
        model->setData(index, comboBox->currentText(), Qt::EditRole);
    }

    // Update editor geometry when showing
    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override {
        Q_UNUSED(index);
        editor->setGeometry(option.rect);
    }

private:
    QStringList m_items;
};


#endif
