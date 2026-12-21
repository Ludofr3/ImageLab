cmake_minimum_required(VERSION 3.20)
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" IMAGELAB_VERSION LIMIT_COUNT 1)
project(ImageLab VERSION ${IMAGELAB_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)


find_package(Qt6 REQUIRED COMPONENTS Widgets Gui)

qt_standard_project_setup()

set(CMAKE_AUTOUIC_SEARCH_PATHS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/app"
)

qt_add_executable(imagelab
  src/app/main.cpp
  src/app/main_window.cpp
  src/app/main_window.hpp
  src/app/main_window.ui
  src/image_view/my_graphics_view.cpp
  src/image_view/my_graphics_view.hpp
  src/image_view/resizable_rect.hpp
  src/panels/crop/crop_panel.cpp
  src/panels/crop/crop_panel.hpp
  src/panels/crop/crop_panel.ui
  src/panels/edit/edit_panel.cpp
  src/panels/edit/edit_panel.hpp
  src/panels/edit/edit_panel.ui
  src/panels/history/history_panel.cpp
  src/panels/history/history_panel.hpp
  src/panels/history/history_panel.ui
  src/panels/info/info_panel.cpp
  src/panels/info/info_panel.hpp
  src/panels/info/info_panel.ui
  src/panels/preset/preset_panel.cpp
  src/panels/preset/preset_panel.hpp
  src/panels/preset/preset_panel.ui
  src/panels/remove/remove_panel.cpp
  src/panels/remove/remove_panel.hpp
  src/panels/remove/remove_panel.ui

)

target_include_directories(imagelab PRIVATE src)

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
        target_include_directories(${test_name} PRIVATE src tests)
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
        src/image_view/my_graphics_view.cpp
        src/image_view/my_graphics_view.hpp
    )

    add_imagelab_test(tst_main_window
        tests/tst_main_window.cpp
        src/app/main_window.cpp
        src/app/main_window.hpp
        src/app/main_window.ui
        src/image_view/my_graphics_view.cpp
        src/image_view/my_graphics_view.hpp
        src/panels/crop/crop_panel.cpp
        src/panels/crop/crop_panel.hpp
        src/panels/edit/edit_panel.cpp
        src/panels/edit/edit_panel.hpp
        src/panels/history/history_panel.cpp
        src/panels/history/history_panel.hpp
        src/panels/info/info_panel.cpp
        src/panels/info/info_panel.hpp
        src/panels/preset/preset_panel.cpp
        src/panels/preset/preset_panel.hpp
        src/panels/remove/remove_panel.cpp
        src/panels/remove/remove_panel.hpp
        ressources/editor.qrc
    )

endif()

include(cmake/Packaging.cmake)
