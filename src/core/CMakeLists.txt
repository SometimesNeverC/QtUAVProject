add_executable(core
    main.cpp
    modulebase.cpp modulebase.h
)

# 头文件搜索路径
# 这里用 PRIVATE 而非 PUBLIC，因为 App 是最终端，没有其他 target 依赖它。
# PRIVATE 表示只有 App 自己能 include 当前目录。
target_include_directories(core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(core PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)