cmake_minimum_required(VERSION 3.22)
add_subdirectory(./backward-cpp)

project(SMART)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 14)

set(CMAKE_CXX_FLAGS "-g -Wall")

set(CMAKE_BUILD_TYPE Debug)

include_directories(
    ${CMAKE_SOURCE_DIR}/include 
    ${CMAKE_SOURCE_DIR}/src/sqlite
    ${CMAKE_SOURCE_DIR}/src/pool
    ${CMAKE_SOURCE_DIR}/src/task
    ${CMAKE_SOURCE_DIR}/src/work
)

add_compile_options(-l sqlite)

add_executable(smart_home_service 
src/work/thread_worker.cpp
src/pool/thread_pool.cpp
src/sqlite/Column.cpp
src/sqlite/Exception.cpp
src/sqlite/Statement.cpp
src/sqlite/Transaction.cpp
src/sqlite/DataBase.cpp
main.cpp
${BACKWARD_ENABLE}
)

add_backward(smart_home_service)

target_link_libraries(smart_home_service LINK_PUBLIC sqlite3)