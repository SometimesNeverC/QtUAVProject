#include "mapapi.h"

MapApi::MapApi(QObject *parent)
    : QObject(parent),m_netMgr(new QNetworkAccessManager(this))
{
    m_ak = "ermndtUETCVpeJ8vBHGRkvtmZSceV8bp";
    connect(m_netMgr,&QNetworkAccessManager::finished,this,&MapApi::onReplyFinished);
}

void MapApi::requestGeocode(const QString &addr)
{
    QUrl url("https://api.map.baidu.com/geocoding/v3/");
    QUrlQuery q;
    q.addQueryItem("ak",m_ak);
    q.addQueryItem("address",addr);
    q.addQueryItem("output","json");

    url.setQuery(q);
    m_netMgr->get(QNetworkRequest(url));
}

void MapApi::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError)
        return;
    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    emit geocodeResult(doc.object().toVariantMap());
}
