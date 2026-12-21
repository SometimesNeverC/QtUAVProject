//数据统计
#ifndef DATASTATISTICSMODULE_H
#define DATASTATISTICSMODULE_H

#include <QObject>
#include <QList>
#include <QJsonArray>
#include <QJsonObject>

class DataStatisticsModule : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QJsonArray uavList READ getUavList NOTIFY uavListChanged)

public:
    explicit DataStatisticsModule(QObject *parent = nullptr);

    Q_INVOKABLE QJsonArray getUavList() const{return m_uavList;}

signals:
    void uavListChanged();

private:
    QJsonArray m_uavList;//无人机数据信息
};

#endif // DATASTATISTICSMODULE_H
