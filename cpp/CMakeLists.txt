cmake_minimum_required(VERSION 3.20)
project(aoc2026 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

file(GLOB DAY_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/days/*.cpp)
add_executable(aoc2026 src/main.cpp ${DAY_SOURCES})
target_include_directories(aoc2026 PRIVATE src)
target_compile_definitions(aoc2026 PRIVATE
  AOC_INPUT_DIR="${CMAKE_SOURCE_DIR}/../inputs")
target_compile_options(aoc2026 PRIVATE -Wall -Wextra)
if(MINGW)
  # Avoid picking up a mismatched libstdc++-6.dll from another MinGW on PATH.
  target_link_options(aoc2026 PRIVATE -static)
endif()
