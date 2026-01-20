#ifndef RECENTFILES_H
#define RECENTFILES_H

#include <QList>
#include <QDebug>
#include <QSettings>

template <typename T>
class RecentFilesList {
public:
    // Constructor with optional capacity parameter (default 5)
    RecentFilesList(int capacity = 5) : m_capacity(capacity) {}

    // Add a new item, remove oldest if necessary
    void append(const T& item) {
        // If we've reached capacity, remove the oldest item (at the front)
        if (m_items.size() == m_capacity) {
            m_items.removeFirst();
        }

        // Add the new item at the end
        m_items.append(item);
    }

    // Access functions
    QList<T> items() const { return m_items; }
    int size() const { return m_items.size(); }
    bool isEmpty() const { return m_items.isEmpty(); }
    T at(int index) const { return m_items.at(index); }
    T mostRecent() const { return m_items.isEmpty() ? T() : m_items.last(); }
    T oldest() const { return m_items.isEmpty() ? T() : m_items.first(); }
    void clear() { m_items.clear(); }
    int capacity() const { return m_capacity; }

    // Iteration support
    typename QList<T>::const_iterator begin() const { return m_items.begin(); }
    typename QList<T>::const_iterator end() const { return m_items.end(); }

    void saveToSettings(QSettings& settings, const QString& key) {
        settings.beginWriteArray(key);
        for (int i = 0; i < m_items.size(); ++i) {
            settings.setArrayIndex(i);
            settings.setValue("item", QVariant::fromValue(m_items.at(i)));
        }
        settings.endArray();
    }

    void loadFromSettings(QSettings& settings, const QString& key) {
        m_items.clear();
        int size = settings.beginReadArray(key);
        for (int i = 0; i < size; ++i) {
            settings.setArrayIndex(i);
            T item = settings.value("item").value<T>();
            m_items.append(item);
        }
        settings.endArray();
    }

private:
    QList<T> m_items;
    int m_capacity;
};

#endif
