cmake_minimum_required(VERSION 3.16)
project(AtraisBudzets LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ui)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

file(GLOB SOURCES src/*.cpp)
file(GLOB HEADERS include/*.h)

add_executable(AtraisBudzets ${SOURCES} ${HEADERS} ui/MainWindow.ui)
target_include_directories(AtraisBudzets PRIVATE include)
target_link_libraries(AtraisBudzets PRIVATE Qt6::Widgets)