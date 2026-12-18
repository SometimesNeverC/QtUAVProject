

add_library(ui_lib STATIC
    htmlResource.qrc
    mapwidget.h mapwidget.cpp mapwidget.ui
)

set_target_properties(ui_lib PROPERTIES AUTORCC ON)

target_include_directories(ui_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ui_lib PUBLIC
    business_lib
    Qt5::OpenGL           # OpenGL 渲染支持
    Qt5::Widgets
    Qt5::Quick
    Qt5::Qml
    Qt5::WebEngineWidgets
    Qt5::WebChannel
)
