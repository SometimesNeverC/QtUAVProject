
# 最底层

# ---- 创建静态库 ----
# add_library(<名字> STATIC <源文件...>)
# STATIC  → 编译成 .a / .lib 静态库，链接时会被合并到可执行文件中
# SHARED  → 编译成 .so / .dll 动态库，运行时加载（本工程不用）

# ---- 创建可执行文件 ----
# add_executable 和 add_library 的区别：
#   add_library    → 生成 .a / .lib 库文件，不能直接运行
#   add_executable → 生成 .exe / 可执行文件，操作系统可以直接启动

# add_executable() 表示不能被其他库链接，除了标识为:
# INTERFACE, OBJECT, STATIC or SHARED libraries,
# or to executables with the ENABLE_EXPORTS property set.

add_library(storage_lib STATIC
    db/sqlite.cpp
    mapapi/mapapi.h         mapapi/mapapi.cpp
    kmlparser/kmlparser.h   kmlparser/kmlparser.cpp
)

# ---- 头文件搜索路径 ----
# target_include_directories 告诉编译器"去这个目录找 #include 的头文件"。
#
# CMAKE_CURRENT_SOURCE_DIR 是 CMake 内置变量，始终指向当前 CMakeLists.txt
# 所在的目录（即 src/storage/）。这样做的好处是路径不硬编码，移动目录后不用改。
#
# PUBLIC 关键字表示"自己需要，依赖者也继承"：
#   - storage_lib 自己的 .cpp 能 #include "modulebase.h"（不加 src/storage/ 前缀）
#   - 依赖 storage_lib 的 message_bus 也能直接 #include "modulebase.h"
#
# 三种可见性对比：
#   PRIVATE   — 只有 storage_lib 自己能 include，依赖者看不到
#   INTERFACE — storage_lib 自己不需要，但依赖者需要（纯头文件库常用）
#   PUBLIC    — storage_lib 需要 + 依赖者也继承（最常用）
target_include_directories(storage_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(storage_lib PUBLIC
    Qt5::Core
    Qt5::Network
)