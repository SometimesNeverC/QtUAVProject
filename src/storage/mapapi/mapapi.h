#ifndef MAPAPI_H
#define MAPAPI_H

#include <QObject>

class MapApi : public QObject
{
    Q_OBJECT
public:
    explicit MapApi(QObject *parent = nullptr);

signals:
};

#endif // MAPAPI_H
