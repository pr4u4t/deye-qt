#ifndef NUMBERFORMATRENDERER_H
#define NUMBERFORMATRENDERER_H

#include <QStyledItemDelegate>
#include <QApplication>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>

#include "styledrenderer.h"

class NumberFormatDelegate : public StatusColorDelegate{
    Q_OBJECT

public:
    enum DisplayFormat {
        Decimal,
        Hexadecimal
    };

    NumberFormatDelegate(QObject* parent = nullptr)
        : StatusColorDelegate(parent)
        , m_format(Decimal) {
    }

    void setDisplayFormat(DisplayFormat format) {
        m_format = format;
    }

    DisplayFormat displayFormat() const {
        return m_format;
    }

	bool isHex() const {
		return m_format == Hexadecimal;
	}

	bool isDecimal() const {
		return m_format == Decimal;
	}

    void setHex(bool value) {
		m_format = value ? Hexadecimal : Decimal;
    }

    QString displayText(const QVariant& value, const QLocale& locale) const override {
        const auto type = value.userType();
        if (type == QMetaType::Int ||
            type == QMetaType::UInt ||
            type == QMetaType::LongLong ||
            type == QMetaType::ULongLong ||
            value.toInt() > 0) {

            if (m_format == Hexadecimal) {
                // Format as hex with "0x" prefix
                return "0x" + QString::number(value.toLongLong(), 16).toUpper();
            }
        }

        // Default formatting for decimal or non-numeric types
        return QStyledItemDelegate::displayText(value, locale);
    }

private:
    DisplayFormat m_format;
};

#endif // NUMBERFORMATRENDERER_H