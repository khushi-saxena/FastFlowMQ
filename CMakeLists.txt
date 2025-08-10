cmake_minimum_required(VERSION 3.10)
project(FastFlowMQ)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "-O3 -march=native -Wall -Wextra")

include_directories(include)

add_executable(main src/main.cpp)
add_executable(benchmark benchmark/benchmark.cpp)
