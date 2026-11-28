cmake_minimum_required(VERSION 3.20)
project(ImageLab VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()
qt_add_executable(imagelab 
  src/main.cpp
  src/mainwindow.cpp
  include/mainwindow.hpp
)

target_include_directories(imagelab PRIVATE include)

target_link_libraries(imagelab
  PRIVATE
    Qt6::Widgets
)

target_compile_options(imagelab PRIVATE
  -Wall
  -Wextra
)


