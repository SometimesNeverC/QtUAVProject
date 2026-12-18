#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include "mapwidget.h"
#include "mapapi/mapapi.h"
#include "geofence/geofencemodule.h"
#include "http/httpserver.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    QWidget *m_widget = nullptr;
    QVBoxLayout *mainLayout = nullptr;

    MapWidget *m_show = nullptr;
    HttpServer m_server;
    MapApi m_mapApi;
    GeofenceModule m_geo;
};
#endif // MAINWINDOW_H
