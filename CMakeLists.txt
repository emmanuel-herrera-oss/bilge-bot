cmake_minimum_required(VERSION 3.31)
set(CMAKE_CXX_COMPILER "clang++")
project(bilge_bot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# First, find sdbus-c++
find_package(sdbus-c++ REQUIRED)

# Use the sdbus-c++ target in SDBusCpp namespace
add_executable(bilge_bot main.cc portal_client.cc image.cc solver.cc board.cc puzzle_window.cc)
target_link_libraries(bilge_bot PRIVATE SDBusCpp::sdbus-c++)
