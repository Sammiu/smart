project(smartCore)

set(sourceFiles 
  ${CMAKE_CURRENT_SOURCE_DIR}/src/BLEManager.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/BluetoothAction.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/BluetoothLE.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/BluetoothSender.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/SceneExecutor.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/SerialPort.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/UdpServer.cpp
)

source_group(sourceFiles)
add_library(${PROJECT_NAME} SHARED ${sourceFiles})
add_library(lib::smartCore ALIAS ${PROJECT_NAME})

message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src")


target_include_directories(${PROJECT_NAME} 
     PUBLIC 
     ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME}
    dataAccess 
    simplebluez::simplebluez
    app_global
)