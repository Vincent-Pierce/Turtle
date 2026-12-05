cmake_minimum_required(VERSION 3.14)
project(TurtleGraphics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(CLI11_PRECOMPILED "Build CLI11 as a precompiled static library" OFF)

if(CLI11_PRECOMPILED)
  add_library(cli11 STATIC src/cli11.cpp)
  target_include_directories(cli11 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/inc)
  target_compile_definitions(cli11 PUBLIC CLI11_COMPILE)
endif()

# Define our library target (interface since it is header-only)
add_library(turtle_lib INTERFACE)
target_include_directories(turtle_lib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/inc/command
)

if(CLI11_PRECOMPILED)
  target_link_libraries(turtle_lib INTERFACE cli11)
endif()

add_executable(turtle_interpreter src/main.cpp)
target_link_libraries(turtle_interpreter PRIVATE turtle_lib)

# Fetch GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Enable testing and add test target
enable_testing()
add_executable(smoke_test tests/smoke_test.cpp)
target_link_libraries(smoke_test PRIVATE
    turtle_lib
    gtest_main
  gmock
)
include(GoogleTest)
gtest_discover_tests(smoke_test)
