cmake_minimum_required(VERSION 3.16)

project(UAVControlPlatform VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 REQUIRED COMPONENTS
    Core              # Qt 核心：QObject、QString、QTimer、事件循环等
    Widgets           # 桌面控件：QMainWindow、QPushButton、QComboBox 等
    SerialPort        # 串口通信：QSerialPort、QSerialPortInfo
    Network           # 网络通信：QUdpSocket、QTcpSocket 等
    OpenGL            # OpenGL 渲染窗口（Qt5 中对应 Qt5::OpenGL）
    Quick             # QML 引擎（ui_lib 链接 Qt5::Quick / Qt5::Qml 所需）
    Qml               # QML 语言运行时
    QuickWidgets      # 在 QWidget 窗口中嵌入 QML 界面
    WebEngineWidgets  # 嵌入式浏览器窗口：用于加载百度地图网页
    WebChannel        # C++ 与网页 JavaScript 双向通信通道；
    # Mqtt
)

if(MSVC)
    add_compile_options(/utf-8)
endif()


# ---- 子目录（严格按依赖顺序） ----
# add_subdirectory() 告诉 CMake "去这个目录找 CMakeLists.txt 并处理它"。
# 顺序非常重要：必须先定义被依赖的 target，后面的 target 才能引用它。
add_subdirectory(src/storage)      # 底层，无其他业务依赖
add_subdirectory(src/message_bus)  # 依赖 storage（可选，如果消息里要转发外部接口结果）
add_subdirectory(src/business)     # 依赖 storage、message_bus
add_subdirectory(src/ui)           # 依赖 message_bus、business
add_subdirectory(src/app)          # 依赖上面全部