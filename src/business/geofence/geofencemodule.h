#ifndef GEOFENCEMODULE_H
#define GEOFENCEMODULE_H

#include <QObject>
#include <QVariant>

class GeofenceModule : public QObject
{
    Q_OBJECT
public:
    explicit GeofenceModule(QObject *parent = nullptr);

    // 简单围栏判断
    bool pointInPolygon(double lon, double lat, const QVariantList &polygon);

signals:
    void alertTriggered(const QString &info);
};

#endif // GEOFENCEMODULE_H
