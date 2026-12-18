#include "geofencemodule.h"

GeofenceModule::GeofenceModule(QObject *parent)
    : QObject{parent}
{}


bool GeofenceModule::pointInPolygon(double lon, double lat, const QVariantList &polygon)
{

    Q_UNUSED(lon); Q_UNUSED(lat); Q_UNUSED(polygon);
    return false;
}