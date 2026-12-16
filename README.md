# ImageLab

## Building and editing the interface

ImageLab uses CMake and Qt 6 Widgets. Open the repository's `CMakeLists.txt`
in Qt Creator, select a Qt 6 kit, and configure the project. Build and test
from a terminal with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The main window layout, menus, toolbar actions, and promoted widgets are in
`ui/main_window.ui`; the crop controls are in `ui/crop_panel.ui`. Open either
file in Qt Creator and select **Design** to edit it. CMake runs UIC during the
build, so generated `ui_*.h` files should not be edited or committed.
