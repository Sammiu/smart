project(DataAccess)

set(DataAccess_DAL
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryAttrDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryServiceDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/DeviceDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/KnxDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/SpaceDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/UserDal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/WirelessDal.cpp
)

source_group(src FILES ${DataAccess_DAL})

add_library(${PROJECT_NAME} SHARED
    ${DataAccess_DAL}
)

add_library(lib::DataAccess ALIAS ${PROJECT_NAME})

message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include")

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME} SQLiteCpp)