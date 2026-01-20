#ifndef STYLEDRENDERER_H
#define STYLEDRENDERER_H

#include <QApplication>
#include <QTableView>
#include <QStandardItemModel>
#include <QStyledItemDelegate>
#include <QPainter>

class StatusColorDelegate : public QStyledItemDelegate {
public:
    enum Status { Normal, Warning, Error, Success };

    StatusColorDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}

    void paint(QPainter* painter, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override {
        // Get the status value from the model
        QVariant statusData = index.data(Qt::UserRole);
        Status status = Normal;
        if (statusData.isValid()) {
            status = static_cast<Status>(statusData.toInt());
        }

        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);

        // Get the base background color (alternating row color)
        QColor baseColor = (index.row() % 2 == 0) ?
            option.palette.color(QPalette::Base) :
            option.palette.color(QPalette::AlternateBase);

        // Apply color based on status with blending
        switch (status) {
        case Normal:
            // Use default alternating row color
            painter->fillRect(option.rect, baseColor);
            break;
        case Warning:
        {
            // Blend yellow warning with base color
            QColor warningColor(255, 255, 150, 150); // Semi-transparent yellow
            QColor blendedColor = blendColors(baseColor, warningColor);
            painter->fillRect(option.rect, blendedColor);
        }
        break;
        case Error:
        {
            // Blend red error with base color
            QColor errorColor(255, 150, 150, 150); // Semi-transparent red
            QColor blendedColor = blendColors(baseColor, errorColor);
            painter->fillRect(option.rect, blendedColor);
        }
        break;
        case Success:
        {
            // Blend green success with base color
            QColor successColor(150, 255, 150, 150); // Semi-transparent green
            QColor blendedColor = blendColors(baseColor, successColor);
            painter->fillRect(option.rect, blendedColor);
        }
        break;
        }

        // Draw the item content
        QStyledItemDelegate::paint(painter, opt, index);
    }

    QColor blendColors(const QColor& baseColor, const QColor& overlayColor) const {
        // Calculate alpha blending
        qreal alpha = overlayColor.alphaF();
        qreal inverseAlpha = 1.0 - alpha;

        // Blend RGB components
        int r = qRound(baseColor.red() * inverseAlpha + overlayColor.red() * alpha);
        int g = qRound(baseColor.green() * inverseAlpha + overlayColor.green() * alpha);
        int b = qRound(baseColor.blue() * inverseAlpha + overlayColor.blue() * alpha);

        return QColor(r, g, b);
    }
};

#endif
