#ifndef DOUBLESPINRENDERER_H
#define DOUBLESPINRENDERER_H

#include <QStyledItemDelegate>
#include <QDoubleSpinBox>
#include <QPainter>
#include <QApplication>
#include <QTableView>

#include "styledrenderer.h"

class DoubleSpinBoxDelegate : public StatusColorDelegate {
    Q_OBJECT

public:
    DoubleSpinBoxDelegate(double min = 0.0, double max = 100.0, double step = 0.1,
        int decimals = 2, QObject* parent = nullptr)
        : StatusColorDelegate(parent)
        , m_min(min)
        , m_max(max)
        , m_step(step)
        , m_decimals(decimals) {
    }

    // Custom painting for the cell
    /*
    void paint(QPainter* painter, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override
    {
        // Get the value from model
        QVariant value = index.data(Qt::EditRole);
        QString displayText;

        if (value.canConvert<double>()) {
            double number = value.toDouble();
            displayText = QString::number(number, 'f', m_decimals);
        }
        else {
            displayText = value.toString();
        }

        // Check if item is selected
        if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
            painter->setPen(option.palette.highlightedText().color());
        }
        else {
            painter->setPen(option.palette.text().color());
        }

        // Right-align the text for numbers
        QRect textRect = option.rect.adjusted(5, 0, -5, 0);
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignRight, displayText);
    }
    */

    // Create editor when user starts editing
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override
    {
        Q_UNUSED(option);
        Q_UNUSED(index);

        QDoubleSpinBox* editor = new QDoubleSpinBox(parent);
        editor->setFrame(false);
        editor->setMinimum(m_min);
        editor->setMaximum(m_max);
        editor->setSingleStep(m_step);
        editor->setDecimals(m_decimals);

        return editor;
    }

    // Set the editor data from the model
    void setEditorData(QWidget* editor, const QModelIndex& index) const override
    {
        double value = index.model()->data(index, Qt::EditRole).toDouble();
        QDoubleSpinBox* spinBox = static_cast<QDoubleSpinBox*>(editor);
        spinBox->setValue(value);
    }

    // Set the model data from the editor
    void setModelData(QWidget* editor, QAbstractItemModel* model,
        const QModelIndex& index) const override
    {
        QDoubleSpinBox* spinBox = static_cast<QDoubleSpinBox*>(editor);
        spinBox->interpretText(); // Make sure the value is updated
        model->setData(index, spinBox->value(), Qt::EditRole);
    }

    // Update editor geometry when showing
    void updateEditorGeometry(QWidget* editor, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override
    {
        Q_UNUSED(index);
        editor->setGeometry(option.rect);
    }

private:
    double m_min;
    double m_max;
    double m_step;
    int m_decimals;
};


#endif
