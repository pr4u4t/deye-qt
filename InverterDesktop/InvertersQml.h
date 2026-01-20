#ifndef INVERTERDESKTOP_H
#define INVERTERDESKTOP_H

#include <inverterrepository.h>

class InvertersQml : public InverterRepository {
    Q_OBJECT

public:
    InvertersQml(const QString& path);

    Q_INVOKABLE Inverter* create(const QString& manufacturer, const QString& model, const QString& name) override;

    Q_INVOKABLE Inverter* create(const QJsonObject& settings, const QString& manufacturer, const QString& model) override;

    ~InvertersQml();

private:
};

#endif // INVERTERDESKTOP_H