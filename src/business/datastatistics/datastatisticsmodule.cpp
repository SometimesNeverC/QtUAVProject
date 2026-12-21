#include "datastatisticsmodule.h"

DataStatisticsModule::DataStatisticsModule(QObject *parent)
    : QObject{parent}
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

}

void DataStatisticsModule::updateUavBattery(const QString &id, int battery)
{

}
