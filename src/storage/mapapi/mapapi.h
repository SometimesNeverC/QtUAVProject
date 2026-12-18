#ifndef MAPAPI_H
#define MAPAPI_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>

class MapApi : public QObject
{
    Q_OBJECT
public:
    explicit MapApi(QObject *parent = nullptr);

    void requestGeocode(const QString &addr);
signals:
    void geocodeResult(const QVariantMap &result);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *m_netMgr;
    QString m_ak;
};

#endif // MAPAPI_H
