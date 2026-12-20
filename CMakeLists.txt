cmake_minimum_required(VERSION 3.26)

project(software-renderer
    LANGUAGES CXX
    VERSION 0.1.0
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(software-renderer
    src/main.cpp
    src/tga.cpp
)

target_include_directories(software-renderer PRIVATE include)

if(MSVC)
    target_compile_options(software-renderer PRIVATE /W4 /Zc:__cplusplus /Zc:preprocessor)
else()
    target_compile_options(software-renderer PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
endif()
