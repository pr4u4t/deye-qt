#ifndef CONNECTIONINDICATOR_H
#define CONNECTIONINDICATOR_H

#include <QWidget>
#include <QPainter>

class ConnectionIndicator : public QWidget {
public:
    enum ConnectionState {
        Disconnected,
		Connecting,
        Connected
    };

    explicit ConnectionIndicator(QWidget* parent = nullptr) : QWidget(parent), m_state(Disconnected) {
        // Set fixed size for the indicator
        setFixedSize(16, 16);
    }

    void setState(ConnectionState state) {
        if (m_state != state) {
            m_state = state;
            update(); // Trigger repaint
        }
    }

    ConnectionState state() const {
        return m_state;
    }

protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        // Determine color based on state
        QColor color = (m_state == Connected) ? QColor(0, 180, 0) : QColor(200, 0, 0);

        // Draw the circle
        painter.setBrush(color);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(2, 2, width() - 4, height() - 4);

        // Add a subtle gradient for 3D effect
        QRadialGradient gradient(8, 8, 8);
        gradient.setColorAt(0, QColor(255, 255, 255, 70));
        gradient.setColorAt(1, QColor(0, 0, 0, 10));
        painter.setBrush(gradient);
        painter.drawEllipse(2, 2, width() - 4, height() - 4);
    }

private:
    ConnectionState m_state;
};

#endif
