cmake_minimum_required(VERSION 3.15)
project(lab4_three_fat_men LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab4 main.cpp)

if (UNIX AND NOT APPLE)
    target_link_libraries(lab4 PRIVATE pthread)
endif()
