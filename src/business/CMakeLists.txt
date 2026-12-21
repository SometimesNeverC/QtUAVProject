
add_library(business_lib STATIC
    geofence/geofencemodule.h   geofence/geofencemodule.cpp
    pathplan/pathplanmodule.h   pathplan/pathplanmodule.cpp
    alarm/alarmmodule.h         alarm/alarmmodule.cpp
    stat/statmodule.h           stat/statmodule.cpp
    datastatistics/datastatisticsmodule.h datastatistics/datastatisticsmodule.cpp
)

target_include_directories(business_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 依赖消息层
target_link_libraries(business_lib PUBLIC
    message_bus_lib
)