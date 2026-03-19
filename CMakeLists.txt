cmake_minimum_required(VERSION 3.14)
project(RingBuffer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")

add_library(ring_buffer src/ring_buffer.cpp)
target_include_directories(ring_buffer PUBLIC src)

find_package(GTest REQUIRED)

add_subdirectory(tests)
