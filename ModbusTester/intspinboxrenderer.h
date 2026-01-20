#ifndef INTSPINBOXRENDERER_H
#define INTSPINBOXRENDERER_H

#include <QStyledItemDelegate>
#include <QSpinBox>
#include <QPainter>
#include <QApplication>
#include <QTableView>

#include "numberformatrenderer.h"

class IntegerSpinBoxDelegate : public NumberFormatDelegate
{
    Q_OBJECT

public:
    IntegerSpinBoxDelegate(int min = 0, int max = 100, int step = 1,
        QObject* parent = nullptr)
        : NumberFormatDelegate(parent)
        , m_min(min)
        , m_max(max)
        , m_step(step) {
    }

    // Create editor when user starts editing
    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override
    {
        Q_UNUSED(option);
        Q_UNUSED(index);

        QSpinBox* editor = new QSpinBox(parent);
        editor->setFrame(false);
        editor->setMinimum(m_min);
        editor->setMaximum(m_max);
        editor->setSingleStep(m_step);

        if (isHex() == true) {
			editor->setDisplayIntegerBase(16);
			editor->setPrefix("0x");
		} else {
			editor->setDisplayIntegerBase(10);
        }

        return editor;
    }

    // Set the editor data from the model
    void setEditorData(QWidget* editor, const QModelIndex& index) const override
    {
        int value = index.model()->data(index, Qt::EditRole).toInt();
        QSpinBox* spinBox = static_cast<QSpinBox*>(editor);
        spinBox->setValue(value);
    }

    // Set the model data from the editor
    void setModelData(QWidget* editor, QAbstractItemModel* model,
        const QModelIndex& index) const override
    {
        QSpinBox* spinBox = static_cast<QSpinBox*>(editor);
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
    int m_min;
    int m_max;
    int m_step;
};

#endif
