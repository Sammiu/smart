project(dataAccess)

set(dataAccess_DAL
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/DeviceDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/FeatDefDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/InfraredDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/LoggerDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/OperationLogger.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/PanelKeyLogDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ProductDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/RFrequencyDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/SceneActionDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/SceneDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/SceneExecRecordDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/SceneTriggerDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/SpaceDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/UserDal.cpp
)

source_group(src FILES ${dataAccess_DAL})

add_library(${PROJECT_NAME} SHARED ${dataAccess_DAL})
add_library(lib::dataAccess ALIAS ${PROJECT_NAME})
# add_library(lib::utils ALIAS ${PROJECT_NAME})


message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include")

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME} SQLiteCpp app_global)  