cmake_minimum_required(VERSION 3.20)
project(Trodo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Trodo main.cpp
        task.cpp
        task.hpp
        task_list.cpp
        task_list.hpp)

target_compile_options(Trodo PRIVATE -Wall -Wextra -Wpedantic)