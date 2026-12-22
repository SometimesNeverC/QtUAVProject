//数据统计
#ifndef DATASTATISTICSMODULE_H
#define DATASTATISTICSMODULE_H

#include <QObject>
#include <QList>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>

class DataStatisticsModule : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QJsonArray uavList READ getUavList NOTIFY uavListChanged)
    Q_PROPERTY(QJsonArray taskList READ getTaskList NOTIFY taskListChanged)

public:
    explicit DataStatisticsModule(QObject *parent = nullptr);

    Q_INVOKABLE QJsonArray getUavList() const{
        // qDebug() << "getUavList, size:" << m_uavList.size();
        return m_uavList;
    }
    Q_INVOKABLE QJsonArray getTaskList() const{return m_taskList;}

    void updateUavBattery(const QString &id, int battery);
    void initData();

signals:
    void uavListChanged();
    void taskListChanged();

private:
    QJsonArray m_uavList;//无人机数据信息
    QJsonArray m_taskList;//任务数据信息
};

#endif // DATASTATISTICSMODULE_H
