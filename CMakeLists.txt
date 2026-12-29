cmake_minimum_required(VERSION 3.25)
project(bubblegum LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # lets editors (clangd) find our headers and flags

# Debug unless told otherwise with -DCMAKE_BUILD_TYPE=Release
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# Runtime checks for memory errors and undefined behaviour, Debug only
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# Before the warnings below, so they don't apply to GoogleTest's own code
include(FetchContent)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
  GIT_SHALLOW ON
  SYSTEM)
FetchContent_MakeAvailable(googletest)

add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion)

add_library(engine src/board.cpp src/rules.cpp src/evaluate.cpp src/search.cpp)
target_include_directories(engine PUBLIC include)

add_executable(bubblegum src/main.cpp)
target_link_libraries(bubblegum PRIVATE engine)

add_executable(bench src/bench.cpp)
target_link_libraries(bench PRIVATE engine)

enable_testing()
include(GoogleTest)
add_executable(tests tests/test_board.cpp tests/test_rules.cpp tests/test_search.cpp)
target_link_libraries(tests PRIVATE engine GTest::gtest_main)
gtest_discover_tests(tests)
