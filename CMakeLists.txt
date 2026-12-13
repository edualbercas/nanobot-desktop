cmake_minimum_required(VERSION 3.16)
project(nanobot-desktop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets WebEngineWidgets WebEngineCore)

add_executable(nanobot-desktop
    src/main.cpp
    src/mainwindow.h
    src/mainwindow.cpp
)

target_link_libraries(nanobot-desktop PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::WebEngineWidgets
    Qt6::WebEngineCore
)

# Installation rules
install(TARGETS nanobot-desktop DESTINATION bin)
