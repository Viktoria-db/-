cmake_minimum_required(VERSION 3.15)
project(lab3_coins LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab3 main.cpp)

if (UNIX AND NOT APPLE)
    target_link_libraries(lab3 PRIVATE pthread)
endif()
