cmake_minimum_required(VERSION 3.24)
project(quicksort CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
  FIND_PACKAGE_ARGS NAMES GTest
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(sort_test sort_test.cpp)
target_link_libraries(sort_test GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(sort_test)

add_executable(sort_benchmark benchmark.cpp)
