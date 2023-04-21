cmake_minimum_required(VERSION 3.22)

project(SMART)

set(CMAKE_BUILD_TYPE Debug)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_executable(smart_home_service 
main.cpp
src/pool/thread_pool.cpp
)