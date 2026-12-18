add_library(message_bus_lib STATIC
    mqtt/mqttbackend.h      mqtt/mqttbackend.cpp
    zmq/zeromqbackend.h     zmq/zeromqbackend.cpp
    http/httpserver.h http/httpserver.cpp
)

target_include_directories(message_bus_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 依赖存储层
target_link_libraries(message_bus_lib PUBLIC
    storage_lib
    Qt5::Network               # QUdpSocket、QHostAddress
    Qt5::Core
)