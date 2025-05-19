cmake_minimum_required(VERSION 3.27)
project(cirsim)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_FLAGS_RELEASE "-O2")

find_package(PkgConfig)

add_subdirectory(src/core)
add_subdirectory(src/cmdline)
add_subdirectory(src/window)
add_subdirectory(src/sandbox)
