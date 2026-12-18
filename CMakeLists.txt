cmake_minimum_required(VERSION 3.15)
project(HospitalManagementSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use an installed raylib if there is one, otherwise download and build it
find_package(raylib QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW 1)
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(hospital main.cpp)
target_link_libraries(hospital raylib)
