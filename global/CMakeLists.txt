project(app_global)

set(app_global_Files
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Constants.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryDal.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryServiceDal.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/src/DeviceDal.cpp
)

source_group(src FILES ${app_global_Files})

add_library(${PROJECT_NAME} SHARED  ${app_global_Files})

message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include")

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
