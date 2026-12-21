#ifndef MAPWIDGET_H
#define MAPWIDGET_H

#include <QWidget>
#include <QWebEngineHistory>
#include <QWebEngineHistoryItem>
#include <QWebEnginePage>
#include <QWebEngineView>
#include <QtWebEngineWidgets>
#include <QWebChannel>
#include <QDebug>
#include "mapapi/mapapi.h"
#include "http/httpserver.h"
#include "geofence/geofencemodule.h"
#include "datastatistics/datastatisticsmodule.h"

namespace Ui {
class MapWidget;
}

class MapWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MapWidget(QWidget *parent = nullptr,
                       HttpServer *httpser = nullptr,
                       MapApi *map = nullptr,
                       GeofenceModule *geo = nullptr
                       );
    ~MapWidget();

private:
    Ui::MapWidget *ui;
    QWebChannel *m_webChannel;
    HttpServer *m_httpServer;
    GeofenceModule *m_geoService;
    MapApi *m_mapProxy;
    DataStatisticsModule *m_dataStatistics;
};

#endif // MAPWIDGET_H
