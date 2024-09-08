cmake_minimum_required(VERSION 3.22)

project(smart_home)

set(CMAKE_BUILD_TYPE Debug)
# set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)


# 设置App ini路径和目标路径
set(APP_INI_TARGET_DIR ${CMAKE_SOURCE_DIR}/build)

# 设置脚本路径和目标路径
set(SCRIPT_SOURCE_DIR ${CMAKE_SOURCE_DIR}/scripts)
set(SCRIPT_TARGET_DIR ${CMAKE_SOURCE_DIR}/build)


# 可以根据构建类型（例如 Debug 或 Release）设置不同的编译选项。这可以通过 CMAKE_BUILD_TYPE 变量来实现
# -O3：开启最高级别的优化
# -s：移除可执行文件中的符号表，从而减少文件大小
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS "-g -Wall -fPIC ${CMAKE_CXX_FLAGS}")
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "-O3 -Wall -fPIC ${CMAKE_CXX_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS "-s ${CMAKE_EXE_LINKER_FLAGS}")
endif()

# 在 Release 模式下，通常不需要调试信息。可以通过以下方式确保移除了调试信息：
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "-O3 -Wall -fPIC -DNDEBUG ${CMAKE_CXX_FLAGS}")
endif()

# 链接时，进一步优化可执行文件的大小
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_EXE_LINKER_FLAGS "-s -Wl,--gc-sections ${CMAKE_EXE_LINKER_FLAGS}")
endif()

# set(PAHO_MQTT_C_LIBRARIES paho-mqtt3a)
# set(PAHO_MQTT_CPP_LIBRARIES paho-mqttpp3)

# 添加子目录
add_subdirectory(sqlite_cpp)
add_subdirectory(data_access)
#add_subdirectory(lib/backward-cpp)
add_subdirectory(lib/SimpleBLE/simplebluez)
add_subdirectory(lib/SimpleBLE/simpledbus)
add_subdirectory(utils)

find_package(oatpp 1.3.0 REQUIRED)
find_package(nlohmann_json 3.11.3 REQUIRED)

# 确保目标目录存在
file(MAKE_DIRECTORY ${SCRIPT_TARGET_DIR})

# 包含头文件目录
include_directories(
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/pool
    ${CMAKE_SOURCE_DIR}/src/queue
    ${CMAKE_SOURCE_DIR}/src/device
    ${CMAKE_SOURCE_DIR}/src/dto
    ${CMAKE_SOURCE_DIR}/src/service
    ${CMAKE_SOURCE_DIR}/src/controller
    ${CMAKE_SOURCE_DIR}/src/util
    #${CMAKE_SOURCE_DIR}/lib/backward-cpp
)

# 添加可执行文件
add_executable(${PROJECT_NAME}
    src/core/BLEManager.cpp
    src/core/BluetoothAction.cpp
    src/core/BluetoothLE.cpp
    src/core/BluetoothSender.cpp
    src/core/SceneExecutor.cpp
    src/core/SerialPort.cpp
    src/device/WirelessIR.cpp
    src/device/WirelessRF.cpp
    src/pool/ThreadWorker.cpp
    src/pool/ThreadPool.cpp

    src/service/CategoryService.cpp
    src/service/DeviceService.cpp
    src/service/FeatDefService.cpp
    src/service/InfraredService.cpp
    src/service/ProductService.cpp
    src/service/RFrequencyService.cpp
    src/service/SceneService.cpp
    src/service/SpaceService.cpp
    src/util/Converter.cpp
    main.cpp
)

# 链接库
target_link_libraries(${PROJECT_NAME}
    #backward
    nlohmann_json::nlohmann_json
    oatpp::oatpp
    SQLiteCpp
    dataAccess
    simplebluez::simplebluez
    simpledbus::simpledbus
    utils
  
    # ${PAHO_MQTT_C_LIBRARIES}
    # ${PAHO_MQTT_CPP_LIBRARIES}
)

# 在构建时将脚本复制到build 目录：
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${SCRIPT_SOURCE_DIR}/upgrade.sh ${SCRIPT_TARGET_DIR}/upgrade.sh
)

# 在构建时将App config复制到build 目录：
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/config.json ${APP_INI_TARGET_DIR}/config.ini
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    # 在生成二进制文件后，进一步使用 strip 命令移除符号表可以显著减少文件大小：
    # add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    #     COMMAND ${CMAKE_STRIP} ${PROJECT_NAME}
    #     COMMENT "Stripping symbols from ${PROJECT_NAME}"
    # )
endif()



# include(CPack)
