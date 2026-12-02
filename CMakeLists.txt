cmake_minimum_required(VERSION 3.20)
project(ImageLab VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui)

qt_standard_project_setup()
qt_add_executable(imagelab 
  src/main.cpp
  src/main_window.cpp
  src/label_image.cpp
  src/my_graphics_view.cpp
  src/my_menu.cpp
  src/my_tool_bar.cpp
  
  include/main_window.hpp
  include/label_image.hpp
  include/my_graphics_view.hpp
  include/my_menu.hpp
  include/my_tool_bar.hpp
)

target_include_directories(imagelab PRIVATE include)

target_link_libraries(imagelab
  PRIVATE
    Qt6::Widgets
    Qt6::Gui
)

target_compile_options(imagelab PRIVATE
  -Wall
  -Wextra
)


