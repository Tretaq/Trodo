cmake_minimum_required(VERSION 3.20)
project(Trodo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CURSES_NEED_NCURSES TRUE)
set(CURSES_NEED_WIDE TRUE)
find_package(Curses REQUIRED)
find_package(nlohmann_json 3.2.0 REQUIRED)
add_executable(Trodo main.cpp
        task.cpp
        task.hpp
        task_list.cpp
        task_list.hpp
        query.cpp
        query.hpp
        ui.cpp
        ui.hpp)
target_include_directories(Trodo PRIVATE ${CURSES_INCLUDE_DIRS})
target_compile_options(Trodo PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(Trodo PRIVATE ${CURSES_LIBRARIES})
target_link_libraries(Trodo PRIVATE nlohmann_json::nlohmann_json)