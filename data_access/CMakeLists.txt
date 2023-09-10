project(DataAccess)

set(DataAccess_Export

)

set(DataAccess_DAL
${CMAKE_CURRENT_SOURCE_DIR}/src/dal/CategoryAttrDal.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/dal/CategoryDal.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/dal/CategoryServiceDal.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/dal/DeviceDal.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/dal/KnxDal.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/dal/SpaceDal.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/dal/UserDal.cpp

${CMAKE_CURRENT_SOURCE_DIR}/src/Space.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/Category.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/Device.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/Knx.cpp
${CMAKE_CURRENT_SOURCE_DIR}/src/User.cpp
)

source_group(src FILES ${DataAccess_DAL})

add_library(${PROJECT_NAME} SHARED 
 ${DataAccess_DAL}
)

add_library(lib::DataAccess ALIAS ${PROJECT_NAME})

message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include")

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME} SQLiteCpp)