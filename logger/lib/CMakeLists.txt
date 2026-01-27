# 1 收集库的源代码
file(GLOB SRC_LISTS "src/*.cc")
# 收集原材料：把 src 文件夹下所有的 .cpp 文件找到，存入变量 SRC_LISTS 中

# 2 添加构建⽬标
add_library(MikuLogger STATIC ${SRC_LISTS})
# 生产零部件：用上面找到的源码，生成一个名为 MikuLogger 的静态库（STATIC）。

# 3 设置头文件搜索路径
target_include_directories(MikuLogger PUBLIC
    # 情况A：构建阶段（我自己编译时）
    # 告诉编译器：去当前源码目录下的 include 文件夹找头文件
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    
    # 情况B：安装阶段（别人用我时）
    # 告诉使用者：去安装目录下的 include 文件夹找头文件
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# 4 设置库的默认的出路径
set_target_properties(MikuLogger PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib # 这个内置变量代表构建目录
)

# 5 安装静态库
include(GNUInstallDirs)
install(TARGETS MikuLogger
    EXPORT MikuLoggerTargets
    DESTINATION ${CMAKE_INSTALL_LIBDIR} # lib
)

# 6 安装头文件
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/logger # /usr/local/include/logger/xxx.h
    FILES_MATCHING PATTERN "*.h"
)
# install(FILES include/MikuLog.h  # <--- 在这里列出想暴露的文件，可以写多个
#     DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/logger
# )

# 7 安装导出目标集合 到 构建树
export(EXPORT MikuLoggerTargets
    FILE ${CMAKE_CURRENT_BINARY_DIR}/MikuLoggerTargets.cmake
)

# 8 安装导出目标集合 到 安装树
install(EXPORT MikuLoggerTargets
    FILE MikuLoggerTargets.cmake
    NAMESPACE MikuLogger::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MikuLogger # /usr/local/lib/cmake/MikuLogger/MikuLoggerTargets.cmake
)

# 9 生成find_package所需的 配置文件
include(CMakePackageConfigHelpers)
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/MikuLoggerConfig.cmake
    INSTALL_DESTINATION "lib/cmake/MikuLogger"
)

# 10 安装配置文件到cmake标准的安装路径
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/MikuLoggerConfig.cmake
    DESTINATION "lib/cmake/MikuLogger"
)

# 这两个步骤是为了生成 MikuLoggerConfig.cmake。

# 当别人写 find_package(MikuLogger) 时，
# CMake 就在找这个文件。它负责把第 8 步生成的 Targets 文件引入进来。