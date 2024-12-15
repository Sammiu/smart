project(SQLiteCpp)

add_compile_options(-l sqlite)

add_library(${PROJECT_NAME} SHARED
src/Column.cpp
src/DataBase.cpp
src/Exception.cpp 
src/Statement.cpp
src/Transaction.cpp
)

add_library(lib::SQLiteCpp ALIAS ${PROJECT_NAME})

message("${PROJECT_NAME} - ${CMAKE_CURRENT_SOURCE_DIR}/include")

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME} LINK_PUBLIC sqlite3)