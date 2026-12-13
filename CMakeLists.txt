cmake_minimum_required(VERSION 4.3)
project(Raytracer)

include(FetchContent)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address,undefined -g")

add_executable(raytracer
    src/Main.cpp
    src/Engine.cpp
    src/Camera.cpp
    src/Entity.cpp
)

include_directories(raytracer include)

find_package(SDL3 REQUIRED CONFIG)

option(ENABLE_TRACY "Enable Tracy profiling" OFF)
if(ENABLE_TRACY)
    set(TRACY_ENABLE ON CACHE BOOL "" FORCE)
    set(TRACY_ON_DEMAND ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        tracy
        GIT_REPOSITORY https://github.com/wolfpld/tracy.git
        GIT_TAG v0.15.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(tracy)
    target_link_libraries(raytracer PRIVATE Tracy::TracyClient)
endif()

target_link_libraries(raytracer PRIVATE SDL3::SDL3)
