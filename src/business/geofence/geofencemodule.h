#ifndef GEOFENCEMODULE_H
#define GEOFENCEMODULE_H

#include <QObject>

class GeofenceModule : public QObject
{
    Q_OBJECT
public:
    explicit GeofenceModule(QObject *parent = nullptr);

signals:
};

#endif // GEOFENCEMODULE_H
