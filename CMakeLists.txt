cmake_minimum_required(VERSION 4.00)
project(dataset-baseline-nv VERSION 1.0.0 LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_EXPERIMENTAL_CXX_MODULE_CMAKE_API ON)

#
# ────────────────────────────────────────────────
#   MODULE LIBRARY : ngp::ngp.dataset.nerfsynthetic
# ────────────────────────────────────────────────
#

add_library(ngp.dataset.nerfsynthetic)

target_sources(ngp.dataset.nerfsynthetic
        PUBLIC FILE_SET cxx_modules TYPE CXX_MODULES FILES
        modules/ngp.dataset.nerfsynthetic.ixx
)

include(FetchContent)
FetchContent_Declare(
        threadpool
        GIT_REPOSITORY https://github.com/modular-ngp/threadpool.git
        GIT_TAG master
)
FetchContent_MakeAvailable(threadpool)
target_link_libraries(ngp.dataset.nerfsynthetic PRIVATE threadpool::threadpool)

FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG master
)
FetchContent_MakeAvailable(nlohmann_json)
target_link_libraries(ngp.dataset.nerfsynthetic PRIVATE nlohmann_json::nlohmann_json)

FetchContent_Declare(
        stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG master
)
FetchContent_MakeAvailable(stb)
target_include_directories(ngp.dataset.nerfsynthetic PRIVATE ${stb_SOURCE_DIR})
set(stb_impl "${CMAKE_CURRENT_BINARY_DIR}/stb_image_impl.cpp")
file(WRITE ${stb_impl} "#define STB_IMAGE_IMPLEMENTATION\n#include <stb_image.h>\n")
target_sources(ngp.dataset.nerfsynthetic PRIVATE ${stb_impl})

#
# ────────────────────────────────────────────────
#   EXECUTABLE
# ────────────────────────────────────────────────
#

add_executable(app main.cpp)

target_link_libraries(app
        PRIVATE
        ngp.dataset.nerfsynthetic
)
