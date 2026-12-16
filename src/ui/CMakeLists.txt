

add_library(ui_lib STATIC
    show.h show.cpp
    show.ui
    qml/show.qml
)
target_include_directories(ui_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ui_lib PUBLIC
    business_lib
    # Qt5::OpenGL           # OpenGL 渲染支持
    Qt5::Widgets
    # Qt5::Quick
    # Qt5::Qml
)
