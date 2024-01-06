project(utils)

set(utils_Files
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Constants.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryDal.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/src/CategoryServiceDal.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/src/DeviceDal.cpp
)

source_group(src FILES ${utils_Files})

add_library(${PROJECT_NAME} SHARED  ${utils_Files})

message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include")

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
