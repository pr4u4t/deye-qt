#ifndef INVERTERREPOSITORY_H
#define INVERTERREPOSITORY_H

#include <QObject> 
#include <QDir>
#include <QJsonObject>

#include "inverter.h"

class InverterLoader {
public:
	virtual Inverter* create(const InverterSettings& settings, const QJsonObject& def) const = 0;
};

template<typename T>
class InverterLoaderTpl : public InverterLoader{
public:
    Inverter* create(const InverterSettings& settings, const QJsonObject& def) const {
        return new T(settings, def);
    }
};

class InverterRepository : public QObject {
    Q_OBJECT
public:
    // Delete copy constructor and assignment operator
    InverterRepository(const InverterRepository&) = delete;
    InverterRepository& operator=(const InverterRepository&) = delete;

    static InverterRepository* instance(const QString& path = QString()) {
        if (m_instance == nullptr) {
            m_instance = new InverterRepository(path.isEmpty() ? defaultPath() : path);
        }
        return m_instance;
    }

    static void setInstance(InverterRepository* repo) {
		if (m_instance != nullptr) {
			delete m_instance;
		}
		m_instance = repo;
    }

    Q_INVOKABLE virtual Inverter* create(const QString& manufacturer, const QString& model, const QString& name);

    Q_INVOKABLE virtual  Inverter* create(const QJsonObject& settings, const QString& manufacturer, const QString& model);

    Q_INVOKABLE void remove(const QString& name);

    virtual Inverter* create(const InverterSettings& settings, const QString& manufacturer, const QString& model);

    Q_INVOKABLE Inverter* find(const QString& name) const;

    Q_INVOKABLE QStringList inverterList() const;

    Q_INVOKABLE QString path() const { return m_path; }

    Q_INVOKABLE QList<Inverter*> inverters() const;

    Q_INVOKABLE QStringList definitions() const;

    Q_INVOKABLE QStringList names() const;

	Q_INVOKABLE QStringList manufacturers() const;

	Q_INVOKABLE QStringList models(const QString& manufacturers) const;

    QJsonObject state() const;

	int restoreState(const QJsonObject& state);

private slots:

	void inverterDestroyed(QObject* obj) {
		Inverter* inverter = qobject_cast<Inverter*>(obj);
        if (inverter == nullptr) {
            return;
        }

        if (m_instances.contains(inverter->instance()) == true) {
			m_instances.remove(inverter->instance());
        }
	}

signals:

	void inverterCreated(const QString& name, Inverter* inverter);

	void inverterRemoved(const QString& name);

protected:
    std::optional<const QJsonObject> find(const QString& manufacturer, const QString& model) const;

    explicit InverterRepository(const QString& path) 
        : QObject(nullptr)
        , m_path(path) {}

private:
    

    static QString defaultPath() {
        return QDir::currentPath();
    }

    QString m_path;
    static InverterRepository* m_instance;
    static QMap<QString, InverterLoader*> m_loaders;
    static QMap<QString, Inverter*> m_instances;
};


#endif // _INVERTERREPOSITORY_H