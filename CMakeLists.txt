cmake_minimum_required(VERSION 3.16)
project(SortVisualizerQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(SortVisualizerQt main.cpp)

target_link_libraries(SortVisualizerQt PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)