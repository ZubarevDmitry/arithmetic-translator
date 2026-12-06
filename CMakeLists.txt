cmake_minimum_required(VERSION 3.20)

project(arithmetic_translator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(translator_core
    src/Lexer.cpp
    src/SyntaxAnalyzer.cpp
    src/PostfixConverter.cpp
    src/Evaluator.cpp
)

add_executable(translator src/main.cpp)
target_link_libraries(translator PRIVATE translator_core)

include(FetchContent)

set(BUILD_GMOCK OFF)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(translator_tests tests/tests.cpp)

target_link_libraries(translator_tests PRIVATE
    translator_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(translator_tests)