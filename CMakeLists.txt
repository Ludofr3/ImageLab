cmake_minimum_required(VERSION 3.20)
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" IMAGELAB_VERSION LIMIT_COUNT 1)
project(ImageLab VERSION ${IMAGELAB_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTORCC ON)


find_package(Qt6 REQUIRED COMPONENTS Widgets Gui)

qt_standard_project_setup()

set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui")

qt_add_executable(imagelab
  src/main.cpp
  src/main_window.cpp
  src/crop_panel.cpp
  src/my_graphics_view.cpp
  src/my_menu.cpp
  src/my_tool_bar.cpp

  include/main_window.hpp
  include/crop_panel.hpp
  include/my_graphics_view.hpp
  include/my_menu.hpp
  include/my_tool_bar.hpp
  include/resizable_rect.hpp

  ui/main_window.ui
  ui/crop_panel.ui
)

target_include_directories(imagelab PRIVATE include)

target_link_libraries(imagelab PRIVATE
    Qt6::Widgets
    Qt6::Gui
)

target_sources(imagelab PRIVATE
  ressources/editor.qrc
)

if(MSVC)
    target_compile_options(imagelab PRIVATE /W4)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    target_compile_options(imagelab PRIVATE -Wall -Wextra)
endif()

include(CTest)

if(BUILD_TESTING)
    find_package(Qt6 REQUIRED COMPONENTS Test)

    function(add_imagelab_test test_name)
        qt_add_executable(${test_name} ${ARGN})
        target_include_directories(${test_name} PRIVATE include tests)
        target_link_libraries(${test_name} PRIVATE
            Qt6::Widgets
            Qt6::Gui
            Qt6::Test
        )
        add_test(NAME ${test_name} COMMAND ${test_name})
        set_tests_properties(${test_name} PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        )
    endfunction()

    add_imagelab_test(tst_view
        tests/tst_view.cpp
        src/my_graphics_view.cpp
        include/my_graphics_view.hpp
    )

    add_imagelab_test(tst_editor
        tests/tst_editor.cpp
        src/my_graphics_view.cpp
        src/my_menu.cpp
        src/my_tool_bar.cpp
        include/my_graphics_view.hpp
        include/my_menu.hpp
        include/my_tool_bar.hpp
        ressources/editor.qrc
    )

    add_imagelab_test(tst_main_window
        tests/tst_main_window.cpp
        src/main_window.cpp
        src/crop_panel.cpp
        src/my_graphics_view.cpp
        src/my_menu.cpp
        src/my_tool_bar.cpp
        include/main_window.hpp
        include/crop_panel.hpp
        include/my_graphics_view.hpp
        include/my_menu.hpp
        include/my_tool_bar.hpp
        ui/main_window.ui
        ui/crop_panel.ui
        ressources/editor.qrc
    )

    add_imagelab_test(tst_menu
        tests/tst_menu.cpp
        src/my_menu.cpp
        include/my_menu.hpp
    )

    add_imagelab_test(tst_toolbar
        tests/tst_toolbar.cpp
        src/my_tool_bar.cpp
        src/my_graphics_view.cpp
        include/my_tool_bar.hpp
        include/my_graphics_view.hpp
        ressources/editor.qrc
    )
endif()

include(cmake/Packaging.cmake)
