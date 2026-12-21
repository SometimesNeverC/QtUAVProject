//地理围栏
#ifndef GEOFENCEMODULE_H
#define GEOFENCEMODULE_H

#include <QObject>
#include <QVariant>
#include <QList>

class GeofenceModule : public QObject
{
    Q_OBJECT
public:
    explicit GeofenceModule(QObject *parent = nullptr);

    // 简单围栏判断
    bool pointInPolygon(double lon, double lat, const QVariantList &polygon);

signals:
    void alertTriggered(const QString &info);
private:



};

#endif // GEOFENCEMODULE_H
