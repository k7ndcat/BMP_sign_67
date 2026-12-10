cmake_minimum_required(VERSION 3.16)

project(BMP_sign LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bmp_core
    src/bmp.cpp
    src/watermark.cpp
)

target_include_directories(bmp_core 
    PUBLIC
        include
)

include(CTest)

if(BUILD_TESTING)
    add_executable(watermark_tests
        tests/watermark_tests.cpp
    )

    target_link_libraries(watermark_tests 
        PRIVATE 
            bmp_core
    )

    add_test(
        NAME watermark_tests
        COMMAND watermark_tests
    )
endif()