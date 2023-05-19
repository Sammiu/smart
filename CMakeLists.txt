cmake_minimum_required(VERSION 3.22)

project(SMART)

set(CMAKE_BUILD_TYPE Debug)

include_directories(
    ${CMAKE_SOURCE_DIR}/include 
    ${CMAKE_SOURCE_DIR}/src/pool
    ${CMAKE_SOURCE_DIR}/src/task
    ${CMAKE_SOURCE_DIR}/src/work
)

add_executable(smart_home_service 
src/work/thread_worker.cpp
src/pool/thread_pool.cpp
main.cpp
)