cmake_minimum_required(VERSION 3.16)
project(BmpSign67 LANGUAGES CXX)

# Компилятор использует стандарт C++17.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Общий код программы и тестов.
add_library(core src/arguments.cpp src/bmp.cpp src/watermark.cpp)
target_include_directories(core PUBLIC include)

add_executable(bmp_sign src/main.cpp)
target_link_libraries(bmp_sign PRIVATE core)

# Тесты — обычные программы на C++.
enable_testing()
add_executable(cli_tests tests/test_arguments.cpp)
target_link_libraries(cli_tests PRIVATE core)
add_test(NAME arguments_and_paths COMMAND cli_tests)

add_executable(generate_test_images tests/generate_images.cpp)
add_executable(fixture_tests tests/test_fixtures.cpp)
add_test(NAME bmp_fixtures COMMAND fixture_tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/images")

add_executable(bmp_tests tests/bmp_tests.cpp)
target_link_libraries(bmp_tests PRIVATE core)
add_test(NAME bmp_unit COMMAND bmp_tests)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bmp-test-temp")
set_tests_properties(bmp_unit PROPERTIES
    ENVIRONMENT "TMPDIR=${CMAKE_CURRENT_BINARY_DIR}/bmp-test-temp;TMP=${CMAKE_CURRENT_BINARY_DIR}/bmp-test-temp;TEMP=${CMAKE_CURRENT_BINARY_DIR}/bmp-test-temp")

add_executable(watermark_tests tests/watermark_tests.cpp)
target_link_libraries(watermark_tests PRIVATE core)
add_test(NAME watermark_unit COMMAND watermark_tests)

add_executable(watermark_case tests/watermark_case.cpp)
target_link_libraries(watermark_case PRIVATE core)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/results")

# top-left — ключевой сценарий. Остальные используют ту же проверку,
# меняются только угол и имя выходного файла.
foreach(image gradient_321x181 black_97x63 white_121x81)
    foreach(corner top-left top-right bottom-left bottom-right)
        add_test(NAME watermark_${image}_${corner} COMMAND watermark_case
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/images/${image}.bmp"
            ${corner}
            "${CMAKE_CURRENT_SOURCE_DIR}/watermark.bmp"
            "${CMAKE_CURRENT_BINARY_DIR}/results/${image}_${corner}.bmp")
        set_tests_properties(watermark_${image}_${corner} PROPERTIES LABELS watermark)
    endforeach()
endforeach()

add_test(NAME cli_help COMMAND bmp_sign --help)
add_test(NAME cli_usage COMMAND bmp_sign)
set_tests_properties(cli_usage PROPERTIES WILL_FAIL TRUE)

# Удаляем только результат предыдущего запуска CLI-теста.
add_test(NAME cli_cleanup COMMAND ${CMAKE_COMMAND} -E rm -f "${CMAKE_CURRENT_BINARY_DIR}/cli-output.bmp")
add_test(NAME cli_valid_paths COMMAND bmp_sign
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/images/gradient_321x181.bmp"
    "${CMAKE_CURRENT_BINARY_DIR}/cli-output.bmp" top-left)
set_tests_properties(cli_valid_paths PROPERTIES
    DEPENDS cli_cleanup WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
