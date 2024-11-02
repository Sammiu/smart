project(mqttServer)

set(sourceFiles 
  ${CMAKE_CURRENT_SOURCE_DIR}/src/server/MqttServer.cpp
)

set(PAHO_MQTT_C_LIBRARIES paho-mqtt3a)
set(PAHO_MQTT_CPP_LIBRARIES paho-mqttpp3)

source_group(sourceFiles)
add_library(${PROJECT_NAME} SHARED ${sourceFiles})
add_library(lib::mqttServer ALIAS ${PROJECT_NAME})

find_package(eclipse-paho-mqtt-c REQUIRED)
find_package(PahoMqttCpp 1.4.0 REQUIRED)

message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src")

target_include_directories(${PROJECT_NAME} 
     PUBLIC 
     ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME}
    ${PAHO_MQTT_C_LIBRARIES}
    ${PAHO_MQTT_CPP_LIBRARIES}
    smartCore
    dataAccess 
    app_global
)