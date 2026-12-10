
cmake_minimum_required(VERSION 3.16)

project(BmpWatermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bmp_core
    src/bmp.cpp
)

target_include_directories(bmp_core PUBLIC include)

if(MSVC)
    target_compile_options(bmp_core PRIVATE /W4 /utf-8)
else()
    target_compile_options(bmp_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
