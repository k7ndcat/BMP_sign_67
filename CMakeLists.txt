cmake_minimum_required(VERSION 3.16)
project(BmpSign67 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(cli_core src/arguments.cpp)
target_include_directories(cli_core PUBLIC include)
add_executable(bmp_sign src/main.cpp)
target_link_libraries(bmp_sign PRIVATE cli_core)
if(MSVC)
    target_compile_options(cli_core PRIVATE /W4 /utf-8)
else()
    target_compile_options(cli_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(cli_tests tests/test_arguments.cpp)
    target_link_libraries(cli_tests PRIVATE cli_core)
    add_test(NAME arguments_and_paths COMMAND cli_tests)

    add_executable(generate_test_images tests/generate_images.cpp)
    add_executable(fixture_tests tests/test_fixtures.cpp)
    target_include_directories(fixture_tests PRIVATE tests)
    add_test(NAME bmp_fixtures COMMAND fixture_tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/images")

    # These are explicit scaffolds, not passing watermark integration tests.
    add_executable(watermark_case tests/watermark_case.cpp)
    target_include_directories(watermark_case PRIVATE tests)
    target_link_libraries(watermark_case PRIVATE cli_core)
    foreach(image gradient_321x181 black_64x64 white_121x81)
        foreach(position top-left top-right bottom-left bottom-right)
            set(case_name watermark_${image}_${position})
            add_test(NAME ${case_name} COMMAND watermark_case
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/images/${image}.bmp" ${position})
            set_tests_properties(${case_name} PROPERTIES SKIP_RETURN_CODE 77 LABELS "watermark;pending")
        endforeach()
    endforeach()

    add_test(NAME cli_help COMMAND bmp_sign --help)
    add_test(NAME cli_usage COMMAND bmp_sign)
    set_tests_properties(cli_usage PROPERTIES WILL_FAIL TRUE)
    add_test(NAME cli_valid_paths COMMAND bmp_sign
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/images/gradient_321x181.bmp"
        "${CMAKE_CURRENT_BINARY_DIR}/not-created.bmp" top-left)
endif()
