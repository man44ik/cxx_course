################################################################################

cmake_minimum_required(VERSION 3.28)

################################################################################

project(06_05 VERSION 24.02.06 LANGUAGES CXX)

################################################################################

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

################################################################################

add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic;-Werror>")

################################################################################

set(Boost_USE_STATIC_LIBS    ON)
set(Boost_USE_STATIC_RUNTIME ON)

find_package(Boost 1.90 REQUIRED COMPONENTS filesystem)

################################################################################

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

################################################################################

add_library(version_v1 SHARED source/library_v1.cpp)

add_library(version_v2 SHARED source/library_v2.cpp)

add_executable(06.05 source/main.cpp)

################################################################################

target_link_libraries(06.05 PRIVATE Boost::filesystem Boost::boost ${CMAKE_DL_LIBS})

################################################################################
