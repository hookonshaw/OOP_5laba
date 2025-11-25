cmake_minimum_required(VERSION 3.16)
project(OOP_LAB_5_STACK LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

# Основное приложение
add_executable(lab5_stack
    src/main.cpp
    src/fixed_block.cpp
)

enable_testing()

# Загрузка GoogleTest
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

# Тесты
add_executable(stack_tests
    src/fixed_block.cpp
    tests/tests.cpp
)

target_include_directories(stack_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(stack_tests
    PRIVATE
        gtest
        gtest_main
)

include(GoogleTest)
gtest_discover_tests(stack_tests)