#ifndef SERVICE_H
#define SERVICE_H

#include <QObject>

class Service : public QObject {
	Q_OBJECT

public:

	explicit Service(const QString& name, QObject* parent = nullptr)
		: QObject(parent), 
		m_name(name) {
	}

	virtual ~Service() = default;

	QString name() const { return m_name; }

	virtual bool start() = 0;

	virtual void stop() = 0;

	virtual bool isRunning() const = 0;

	bool restart() {
		if (isRunning()) {
			stop();
		}
		return start();
	}

protected:

	void setName(const QString& name) { m_name = name; }

private:

	QString m_name;
};

#endif