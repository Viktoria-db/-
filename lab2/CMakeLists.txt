cmake_minimum_required(VERSION 3.15)
project(lab2_what_is_going_on LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab2 main.cpp)
add_executable(lab2_no_mutex main_no_mutex.cpp)

if (UNIX AND NOT APPLE)
    target_link_libraries(lab2 PRIVATE pthread)
    target_link_libraries(lab2_no_mutex PRIVATE pthread)
endif()
