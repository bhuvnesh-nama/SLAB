
cmake_minimum_required(VERSION 3.20)

project(slab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(slab
    app/main.cpp
)

target_include_directories(slab
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
