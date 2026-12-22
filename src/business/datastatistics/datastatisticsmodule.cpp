#include "datastatisticsmodule.h"

DataStatisticsModule::DataStatisticsModule(QObject *parent)
    : QObject{parent}
{
    initData();
}

void DataStatisticsModule::updateUavBattery(const QString &id, int battery)
{
    for (int i = 0; i < m_uavList.size(); ++i)
    {
        QJsonObject uav = m_uavList[i].toObject();

        if (uav.value("id").toString() == id)
        {
            uav["battery"] = battery;
            m_uavList.replace(i, uav);
            emit uavListChanged();
            return;
        }
    }
}

void DataStatisticsModule::initData()
{
    m_uavList = QJsonArray{
        QJsonObject{
            {"id", "UAV-001"},
            {"name", "巡检一号"},
            {"online", true},
            {"battery", 86},
            {"location", "成华区·变电一所"},
            {"lng", 104.105},
            {"lat", 30.662}
        },
        QJsonObject{
            {"id", "UAV-002"},
            {"name", "巡检二号"},
            {"online", true},
            {"battery", 64},
            {"location", "锦江区·线路走廊"},
            {"lng", 104.090},
            {"lat", 30.650}
        },
        QJsonObject{
            {"id", "UAV-003"},
            {"name", "巡检三号"},
            {"online", false},
            {"battery", 42},
            {"location", "高新区·园区厂房"},
            {"lng", 104.060},
            {"lat", 30.570}
        },
        QJsonObject{
            {"id", "UAV-004"},
            {"name", "巡检四号"},
            {"online", true},
            {"battery", 91},
            {"location", "武侯区·油气管道"},
            {"lng", 104.040},
            {"lat", 30.630}
        }
    };

    m_taskList = QJsonArray{
        QJsonObject{
            {"target", "110kV 成华线变电站"},
            {"drone", "巡检一号"},
            {"time", "2025-1-1 00:00:00"},
            {"status", "partial"}
        },
        QJsonObject{
            {"target", "输电线路走廊巡检"},
            {"drone", "巡检二号"},
            {"time", "2025-2-7 01:01"},
            {"status", "done"}
        },
        QJsonObject{
            {"target", "园区厂房外观巡检"},
            {"drone", "巡检三号"},
            {"time", "2025-3-10 02:02"},
            {"status", "partial"}
        },
        QJsonObject{
            {"target", "油气管道沿线巡查"},
            {"drone", "巡检四号"},
            {"time", "2025-4-4 03:03"},
            {"status", "done"}
        },
        QJsonObject{
            {"target", "变电站设备精细化巡检"},
            {"drone", "巡检一号"},
            {"time", "2025-5-5 04:04"},
            {"status", "partial"}
        },
        QJsonObject{
            {"target", "输电线路通道树障排查"},
            {"drone", "巡检二号"},
            {"time", "2025-6-6 05:05"},
            {"status", "done"}
        },
    };

    // 初始化完成后通知前端
    emit uavListChanged();
    emit taskListChanged();
}
