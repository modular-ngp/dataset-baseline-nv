cmake_minimum_required(VERSION 4.00)
project(dataset-baseline-nv VERSION 1.0.0 LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(dataset-baseline-nv main.cpp)

# tiny-cuda-nn
include(FetchContent)
FetchContent_Declare(
        threadpool
        GIT_REPOSITORY https://github.com/modular-ngp/threadpool.git
        GIT_TAG master
)
FetchContent_MakeAvailable(threadpool)
target_link_libraries(dataset-baseline-nv PRIVATE threadpool::threadpool)