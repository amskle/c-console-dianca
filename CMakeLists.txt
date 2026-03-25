cmake_minimum_required(VERSION 3.10)
project(restaurant_system VERSION 1.0.0 LANGUAGES C)

# 设置 C 标准
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# 设置默认构建类型
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING
        "Choose the type of build (Debug, Release, RelWithDebInfo, MinSizeRel)"
        FORCE)
endif()

# 根据构建类型设置编译选项
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -O0 -Wall -Wextra -Wpedantic")
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -DNDEBUG -Wall")
elseif(CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -g -Wall")
endif()

# 检测操作系统并设置相应的标志
if(WIN32)
    add_definitions(-D_WIN32)
    set(PLATFORM_LIBS)
elseif(UNIX)
    add_definitions(-D_UNIX)
    # 检测是否为 Linux
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        add_definitions(-D_LINUX)
        set(PLATFORM_LIBS pthread rt)
    endif()
endif()

# 设置源文件列表
set(SOURCES
    main.c
    login.c
    table.c
    menu.c
    order.c
    data.c
    utils.c
)

# 设置头文件列表（用于 IDE 显示）
set(HEADERS
    login.h
    table.h
    menu.h
    order.h
    data.h
    utils.h
)

# 添加可执行文件
add_executable(restaurant_system ${SOURCES} ${HEADERS})

# 设置输出目录
set_target_properties(restaurant_system PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 包含头文件目录
target_include_directories(restaurant_system PRIVATE
    ${CMAKE_SOURCE_DIR}
)

# 链接平台特定的库
target_link_libraries(restaurant_system ${PLATFORM_LIBS})

# 如果项目使用 OpenMP，可以取消注释
# find_package(OpenMP)
# if(OpenMP_C_FOUND)
#     target_link_libraries(restaurant_system OpenMP::OpenMP_C)
# endif()

# 安装规则
install(TARGETS restaurant_system
    RUNTIME DESTINATION bin
)

# 创建运行时需要的目录
add_custom_command(TARGET restaurant_system POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        ${CMAKE_BINARY_DIR}/bin/data
        ${CMAKE_BINARY_DIR}/bin/backup
        ${CMAKE_BINARY_DIR}/bin/logs
    COMMENT "Creating runtime data directories..."
)

# 可选：添加一个自定义目标来运行程序
add_custom_target(run
    COMMAND ${CMAKE_BINARY_DIR}/bin/restaurant_system
    DEPENDS restaurant_system
    COMMENT "Running restaurant_system..."
)

# 可选：添加清理数据的目标
add_custom_target(clean-data
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/bin/data
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/bin/backup
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/bin/logs
    COMMENT "Cleaning runtime data..."
)

# 打印配置信息
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C compiler: ${CMAKE_C_COMPILER}")
message(STATUS "C flags: ${CMAKE_C_FLAGS}")
if(UNIX)
    message(STATUS "Platform: Unix/Linux")
    message(STATUS "Platform libraries: ${PLATFORM_LIBS}")
endif()