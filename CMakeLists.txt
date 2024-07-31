cmake_minimum_required(VERSION 3.22)

project(smart_home_service)

# add_compile_options(-fno-elide-constructors)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_FLAGS "-g -Wall -fPIC ${CMAKE_CXX_FLAGS}")

set(CMAKE_BUILD_TYPE Debug)

# set(PAHO_MQTT_C_LIBRARIES paho-mqtt3a)
# set(PAHO_MQTT_CPP_LIBRARIES paho-mqttpp3)

add_subdirectory(sqlite_cpp)
add_subdirectory(data_access)
add_subdirectory(lib/backward-cpp)
# add_subdirectory(lib/tinyb)
add_subdirectory(lib/SimpleBLE/simplebluez)
add_subdirectory(utils)

find_package(oatpp 1.3.0 REQUIRED)
find_package(nlohmann_json 3.11.3 REQUIRED)

include_directories(
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/ble
    ${CMAKE_SOURCE_DIR}/src/pool
    ${CMAKE_SOURCE_DIR}/src/queue
    ${CMAKE_SOURCE_DIR}/src/device
    ${CMAKE_SOURCE_DIR}/src/dto
    ${CMAKE_SOURCE_DIR}/src/service
    ${CMAKE_SOURCE_DIR}/src/controller
    ${CMAKE_SOURCE_DIR}/src/util
    ${CMAKE_SOURCE_DIR}/lib/backward-cpp
)

add_executable(${PROJECT_NAME}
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
    src/ble/BluetoothLE.cpp
    src/ble/BLEManager.cpp
    src/device/WirelessIR.cpp
    src/device/WirelessRF.cpp
    src/util/Converter.cpp
    src/util/SerialPort.cpp
    main.cpp
)

target_link_libraries(${PROJECT_NAME}
    backward
    nlohmann_json::nlohmann_json
    oatpp::oatpp
    SQLiteCpp
    dataAccess
    simplebluez::simplebluez
    # tinyb
    utils
  
    # ${PAHO_MQTT_C_LIBRARIES}
    # ${PAHO_MQTT_CPP_LIBRARIES}
)
