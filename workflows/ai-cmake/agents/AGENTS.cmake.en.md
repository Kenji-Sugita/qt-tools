# Codex Instructions for Creating and Updating CMakeLists.txt

## General Guidelines

Use modern Qt CMake practices when creating or updating a `CMakeLists.txt`
for Qt 6.

Required rules:

- Use `find_package(Qt6 REQUIRED COMPONENTS ...)`.
- Call `qt_standard_project_setup()` immediately after the first
  `find_package(Qt6 ...)` call.
- Call `qt_standard_project_setup()` before defining targets with commands such as
  `qt_add_executable()`, `add_executable()`, `qt_add_library()`, and
  `add_library()`.
- Use `qt_add_executable()` for Qt application targets whenever
  possible.
- Use `qt_add_library()` for Qt library targets where
  appropriate.
- Link Qt modules using imported targets such as `Qt6::Widgets`, `Qt6::Gui`,
  `Qt6::Core`, and `Qt6::Quick`.
- Do not set `CMAKE_AUTOMOC` or `CMAKE_AUTOUIC` manually unless compatibility
  with versions of Qt earlier than Qt 6.3 is explicitly required.
- Add external dependencies, build options, warning options, or install settings
  only when requested.

## Guidelines for Updating an Existing CMakeLists.txt

- Preserve existing target names, project names, directory layout, and source
  organization wherever possible.
- Preserve the existing code’s QML loading URLs, resource paths, and build output names.
- Explain any changes that could affect behavior before making them, even when
  modernizing legacy CMake code.
- When fixing a build error, prioritize the smallest change that directly addresses the cause.

## Practices to Avoid

As a rule, avoid the following practices in new `CMakeLists.txt` files.

- Global calls to `include_directories()`
- Global calls to `link_libraries()`
- Unnecessary use of `file(GLOB ...)`
- Manually setting `CMAKE_AUTOMOC` / `CMAKE_AUTOUIC` when you can assume Qt 6.3 or later
- Legacy linking that refers to Qt module names directly as strings
- Simply placing QML files in a `.qrc` file and adding that file to the
  `qt_add_executable()` source list

## Pattern 1: Qt Widgets Application

Use case:

- A GUI application that uses `QApplication` and QWidget-based classes.

Guidelines:

- Use `find_package(Qt6 REQUIRED COMPONENTS Widgets)`.
- Use `qt_add_executable()`.
- Link `Qt6::Widgets`.
- Set `WIN32_EXECUTABLE` and `MACOSX_BUNDLE` for GUI applications.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyWidgetsApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(MyWidgetsApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MyWidgetsApp
    PRIVATE
        Qt6::Widgets
)

set_target_properties(MyWidgetsApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 2: Qt Quick / QML Application

Use case:

- An application that uses `QQmlApplicationEngine` and QML.

Guidelines:

- Use `qt_add_qml_module()` for new Qt Quick applications whenever
  possible.
- If `main.cpp` uses `engine.loadFromModule("module", "Main")`, use
  `qt_add_qml_module()`.
- If the existing code loads QML from a `qrc:/...` URL, use
  `qt_add_resources()`.
- Avoid setups that simply add a `.qrc` file to the `qt_add_executable()` source list.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyQuickApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup()

qt_add_executable(MyQuickApp
    main.cpp
)

qt_add_qml_module(MyQuickApp
    URI MyQuickApp
    VERSION 1.0
    QML_FILES
        Main.qml
    RESOURCES
        images/logo.png
)

target_link_libraries(MyQuickApp
    PRIVATE
        Qt6::Quick
)

set_target_properties(MyQuickApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

Example setup compatible with `qrc:/...`:

```cmake
qt_add_executable(layouts
    main.cpp
)

qt_add_resources(layouts "layouts_resources"
    PREFIX "/qt/qml/layouts"
    FILES
        layouts.qml
)
```

In this setup, make sure the URL loaded in `main.cpp` matches `PREFIX`.

```cpp
engine.load(QUrl(QStringLiteral("qrc:/qt/qml/layouts/layouts.qml")));
```

## Pattern 3: Qt Console Application

Use case:

- A command-line application that uses `QCoreApplication`.

Guidelines:

- Use `find_package(Qt6 REQUIRED COMPONENTS Core)`.
- Link `Qt6::Core`.
- Leave `WIN32_EXECUTABLE` and `MACOSX_BUNDLE` unset.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyConsoleApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(MyConsoleApp
    main.cpp
)

target_link_libraries(MyConsoleApp
    PRIVATE
        Qt6::Core
)
```

## Pattern 4: Qt Core Library

Use case:

- A common library that uses Qt Core classes such as QObject, QString, QFile, and QTimer.

Guidelines:

- Use `find_package(Qt6 REQUIRED COMPONENTS Core)`.
- Use `qt_add_library()` for the library target.
- Link `Qt6::Core` as `PUBLIC` if the library's public headers expose Qt Core
  types in its public API.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyCoreLibrary VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_library(MyCoreLibrary
    myobject.cpp
    myobject.h
)

target_link_libraries(MyCoreLibrary
    PUBLIC
        Qt6::Core
)
```

## Pattern 5: Qt Widgets Library

Use case:

- A library that groups QWidget-derived classes or Widgets components.

Guidelines:

- Use `find_package(Qt6 REQUIRED COMPONENTS Widgets)`.
- Link `Qt6::Widgets` as `PUBLIC` if the public API includes QWidget-based classes.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyWidgetsLibrary VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_library(MyWidgetsLibrary
    customwidget.cpp
    customwidget.h
)

target_link_libraries(MyWidgetsLibrary
    PUBLIC
        Qt6::Widgets
)
```

## Pattern 6: Application + Common Library

Use case:

- A setup that puts the main application and shared logic in separate targets.

Guidelines:

- Put shared logic in a library target.
- Link the common library to the application target.
- Declare the common library's dependencies in its own `target_link_libraries()` call.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyAppWithLibrary VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_library(MyAppCore
    appmodel.cpp
    appmodel.h
)

target_link_libraries(MyAppCore
    PUBLIC
        Qt6::Core
)

qt_add_executable(MyApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MyApp
    PRIVATE
        MyAppCore
        Qt6::Widgets
)

set_target_properties(MyApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 7: Project with Multiple Executables

Use case:

- A setup that includes GUI applications, CLI tools, helper utilities, or similar executables in 1 project.

Guidelines:

- Define a separate target for each executable.
- Link each target to only the Qt modules it needs.
- Set `WIN32_EXECUTABLE` and `MACOSX_BUNDLE` only for GUI targets.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyTools VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(MyGuiTool
    gui_main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MyGuiTool
    PRIVATE
        Qt6::Widgets
)

set_target_properties(MyGuiTool PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

qt_add_executable(MyCliTool
    cli_main.cpp
)

target_link_libraries(MyCliTool
    PRIVATE
        Qt6::Core
)
```

## Pattern 8: Test Target Using Qt Test

Use case:

- A setup that uses Qt Test for unit tests.

Guidelines:

- Call `enable_testing()`.
- Use `find_package(Qt6 REQUIRED COMPONENTS Test)`.
- Put the tests in a target separate from the main application.
- Register the tests with CTest using `add_test()`.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyQtTest VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Test)

qt_standard_project_setup()

qt_add_executable(MyQtTest
    tst_mytest.cpp
)

target_link_libraries(MyQtTest
    PRIVATE
        Qt6::Test
)

add_test(NAME MyQtTest COMMAND MyQtTest)
```

## Pattern 9: Application + Tests

Use case:

- A setup that includes the main application and its tests in the same project.

Guidelines:

- Move the logic under test into a separate library.
- Link both the application and the tests to that library.
- Call `enable_testing()` at the project root.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyTestableApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)

qt_standard_project_setup()

qt_add_library(MyAppCore
    calculator.cpp
    calculator.h
)

target_link_libraries(MyAppCore
    PUBLIC
        Qt6::Core
)

qt_add_executable(MyTestableApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MyTestableApp
    PRIVATE
        MyAppCore
        Qt6::Widgets
)

set_target_properties(MyTestableApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

qt_add_executable(MyAppCoreTest
    tst_calculator.cpp
)

target_link_libraries(MyAppCoreTest
    PRIVATE
        MyAppCore
        Qt6::Test
)

add_test(NAME MyAppCoreTest COMMAND MyAppCoreTest)
```

## Pattern 10: Subdirectory Layout

Use case:

- A project organized into multiple directories, such as `src` and `tests`.

Guidelines:

- Use the root `CMakeLists.txt` primarily for project-wide settings and `add_subdirectory()` calls.
- Keep target-specific details in each subdirectory's `CMakeLists.txt` wherever possible.
- As a rule, put `find_package(Qt6 ...)` and `qt_standard_project_setup()`
  at the project root.

Example at the project root:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MySubdirProject VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)

qt_standard_project_setup()

add_subdirectory(src)
add_subdirectory(tests)
```

Example `src/CMakeLists.txt`:

```cmake
qt_add_executable(MySubdirApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MySubdirApp
    PRIVATE
        Qt6::Widgets
)
```

Example `tests/CMakeLists.txt`:

```cmake
qt_add_executable(MySubdirTest
    tst_mytest.cpp
)

target_link_libraries(MySubdirTest
    PRIVATE
        Qt6::Test
)

add_test(NAME MySubdirTest COMMAND MySubdirTest)
```

## Pattern 11: Widgets Application Using Qt Designer .ui Files

Use case:

- A Widgets application that uses `.ui` files created in Qt Designer.

Guidelines:

- In Qt 6.3 and later, `qt_standard_project_setup()` enables AUTOUIC, so as a rule,
  avoid setting `CMAKE_AUTOUIC` manually.
- Include `.ui` files in the target's source list.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyUiApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(MyUiApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(MyUiApp
    PRIVATE
        Qt6::Widgets
)

set_target_properties(MyUiApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 12: Widgets Application Using Resource Files

Use case:

- A Widgets application that embeds icons, images, text files, and similar assets
  as Qt resources.

Guidelines:

- For new setups, prefer `qt_add_resources()` where appropriate over writing a `.qrc` file by hand.
- You may keep an existing `.qrc` file as long as doing so preserves the existing setup.
- Make sure the `:/...` paths in the C++ code match `PREFIX`.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyResourceApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(MyResourceApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

qt_add_resources(MyResourceApp "app_resources"
    PREFIX "/"
    FILES
        icons/app.png
        images/splash.png
)

target_link_libraries(MyResourceApp
    PRIVATE
        Qt6::Widgets
)

set_target_properties(MyResourceApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 13: Application Using Qt Network

Use case:

- An application that uses Qt Network classes such as `QNetworkAccessManager`.

Guidelines:

- Add the `Network` component to `find_package()`.
- Link `Qt6::Network`.
- If the application needs a GUI, also add `Widgets` or `Quick`.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyNetworkApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Network)

qt_standard_project_setup()

qt_add_executable(MyNetworkApp
    main.cpp
    downloader.cpp
    downloader.h
)

target_link_libraries(MyNetworkApp
    PRIVATE
        Qt6::Core
        Qt6::Network
)
```

## Pattern 14: Application Using Qt SQL

Use case:

- An application that uses Qt SQL classes such as `QSqlDatabase`.

Guidelines:

- Add the `Sql` component to `find_package()`.
- Link `Qt6::Sql`.
- Handle database driver placement and distribution separately when needed.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MySqlApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Sql)

qt_standard_project_setup()

qt_add_executable(MySqlApp
    main.cpp
    repository.cpp
    repository.h
)

target_link_libraries(MySqlApp
    PRIVATE
        Qt6::Core
        Qt6::Sql
)
```

## Pattern 15: Application Using Qt Concurrent

Use case:

- An application that uses `QtConcurrent` for parallel processing.

Guidelines:

- Add the `Concurrent` component to `find_package()`.
- Link `Qt6::Concurrent`.
- Even in a GUI application, link parallel processing dependencies only to targets that use them.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyConcurrentApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Concurrent)

qt_standard_project_setup()

qt_add_executable(MyConcurrentApp
    main.cpp
    worker.cpp
    worker.h
)

target_link_libraries(MyConcurrentApp
    PRIVATE
        Qt6::Core
        Qt6::Concurrent
)
```

## Pattern 16: Application Using OpenGL / Qt OpenGL

Use case:

- An application that uses `QOpenGLWidget` or related Qt OpenGL classes.

Guidelines:

- Add `OpenGLWidgets` if you use the `QOpenGLWidget` class for Widgets.
- Add `OpenGL` as needed.
- Link `Qt6::OpenGLWidgets` and any other required Qt modules.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyOpenGLApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGLWidgets)

qt_standard_project_setup()

qt_add_executable(MyOpenGLApp
    main.cpp
    glwidget.cpp
    glwidget.h
)

target_link_libraries(MyOpenGLApp
    PRIVATE
        Qt6::Widgets
        Qt6::OpenGLWidgets
)

set_target_properties(MyOpenGLApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 17: Project Using Translation Files

Use case:

- A project that uses Qt Linguist `.ts` translation files.

Guidelines:

- Add the `LinguistTools` component.
- Use the Qt 6 translation support commands.
- If the project already has a workflow for updating and generating translations, give that workflow priority.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyTranslatedApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(MyTranslatedApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

qt_add_translations(MyTranslatedApp
    TS_FILES
        translations/MyTranslatedApp_ja.ts
)

target_link_libraries(MyTranslatedApp
    PRIVATE
        Qt6::Widgets
)

set_target_properties(MyTranslatedApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 18: Setup with install()

Use case:

- A project whose build outputs are intended for installation.

Guidelines:

- Add `install()` only when requested.
- Specify `BUNDLE` for GUI applications and `RUNTIME` for regular executables.
- For libraries, specify destinations for `LIBRARY`, `ARCHIVE`, and `RUNTIME` as needed.
- Add Qt deployment steps when explicitly required.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyInstallableApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(MyInstallableApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MyInstallableApp
    PRIVATE
        Qt6::Widgets
)

set_target_properties(MyInstallableApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

install(TARGETS MyInstallableApp
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)
```

## Pattern 19: Properties for macOS / Windows GUI Applications

Use case:

- A Widgets or Quick application that launches as a GUI application.

Guidelines:

- Set `WIN32_EXECUTABLE ON` and `MACOSX_BUNDLE ON` for GUI applications.
- Leave these properties unset for console applications and test targets.
- Preserve existing behavior if the project explicitly disables these properties.

Example:

```cmake
set_target_properties(MyGuiApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 20: Setup for Qt Versions Earlier Than 6.3

Use case:

- A project that explicitly supports environments where `qt_standard_project_setup()`
  is unavailable, such as Qt 6.2.

Guidelines:

- Use this setup only if compatibility with Qt versions earlier than 6.3 is explicitly required.
- Do not use `qt_standard_project_setup()`.
- Set `CMAKE_AUTOMOC`, `CMAKE_AUTOUIC`, and `CMAKE_AUTORCC` only as needed.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyQt62App VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MyQt62App
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(MyQt62App
    PRIVATE
        Qt6::Widgets
)
```

## Pattern 21: Environments with Versionless Qt CMake Commands Disabled

Use case:

- An environment where versionless Qt CMake commands such as `qt_add_executable()`
  and `qt_standard_project_setup()` are unavailable because of
  `QT_NO_CREATE_VERSIONLESS_FUNCTIONS` or a similar setting.

Guidelines:

- Use this setup only when versionless commands are explicitly identified as
  disabled.
- Use `qt6_standard_project_setup()` in place of `qt_standard_project_setup()`.
- Use `qt6_add_executable()` in place of `qt_add_executable()`.
- Use `qt6_add_qml_module()` in place of `qt_add_qml_module()`.

Example:

```cmake
cmake_minimum_required(VERSION 3.16)

project(MyVersionedQtApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt6_standard_project_setup()

qt6_add_executable(MyVersionedQtApp
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MyVersionedQtApp
    PRIVATE
        Qt6::Widgets
)
```

## Pattern 22: Qt Quick Controls Application

Use case:

- A QML application that uses Qt Quick Controls such as `ApplicationWindow`,
  `Button`, and `Label`.

Guidelines:

- Use `find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)`.
- Register QML files with `qt_add_qml_module()`.
- Use `QGuiApplication` and `QQmlApplicationEngine` in the C++ code.
- Set `WIN32_EXECUTABLE` and `MACOSX_BUNDLE` for the GUI application.

Example:

```cmake
find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)

qt_standard_project_setup()

qt_add_executable(MyControlsApp
    main.cpp
)

qt_add_qml_module(MyControlsApp
    URI MyControlsApp
    VERSION 1.0
    QML_FILES
        Main.qml
)

target_link_libraries(MyControlsApp
    PRIVATE
        Qt6::Quick
)

set_target_properties(MyControlsApp PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)
```

## Pattern 23: Application with Multiple QML Files

Use case:

- An application with `Main.qml` and additional QML components organized into directories such as `components/`.

Guidelines:

- Explicitly list every QML file in the `QML_FILES` argument to
  `qt_add_qml_module()`.
- Preserve the QML files' directory structure when registering them.

Example:

```cmake
qt_add_qml_module(MyMultiQmlApp
    URI MyMultiQmlApp
    VERSION 1.0
    QML_FILES
        Main.qml
        components/StatusPanel.qml
        components/ToolBar.qml
)
```

## Pattern 24: Application with QML Resources

Use case:

- Applications that reference supporting files such as images, fonts, and JSON from QML.

Guidelines:

- List QML files under `QML_FILES` and assets such as images and fonts under `RESOURCES`.
- Prefer the `RESOURCES` argument to `qt_add_qml_module()` over writing a new `.qrc`
  file by hand.

Example:

```cmake
qt_add_qml_module(MyQmlResourceApp
    URI MyQmlResourceApp
    VERSION 1.0
    QML_FILES
        Main.qml
    RESOURCES
        images/logo.png
        fonts/Inter-Regular.ttf
)
```

## Pattern 25: Applications That Expose a C++ Backend to QML

Use case:

- Applications that use `QObject`-derived classes from QML.

Guidelines:

- Include the C++ backend's `.cpp` and `.h` files in the executable target.
- If you use `qmlRegisterType()`, add the `Qml` component as well.
- Use the same URI in QML and in the C++ registration.

Example:

```cmake
find_package(Qt6 REQUIRED COMPONENTS Quick Qml)

qt_add_executable(MyBackendApp
    main.cpp
    backend.cpp
    backend.h
)

qt_add_qml_module(MyBackendApp
    URI MyBackendApp
    VERSION 1.0
    QML_FILES
        Main.qml
)

target_link_libraries(MyBackendApp
    PRIVATE
        Qt6::Quick
        Qt6::Qml
)
```

## Pattern 26: Applications That Use QML Singletons

Use case:

- Applications that share themes, settings, constants, or similar values through QML singletons.

Guidelines:

- Add `pragma Singleton` to the singleton QML file.
- In CMake, specify
  `set_source_files_properties(... QT_QML_SINGLETON_TYPE TRUE)`.

Example:

```cmake
set_source_files_properties(Theme.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE
)

qt_add_qml_module(MySingletonApp
    URI MySingletonApp
    VERSION 1.0
    QML_FILES
        Main.qml
        Theme.qml
)
```

## Pattern 27: QML Applications That Retain Existing qrc:/ Loading

Use case:

- Applications whose existing code loads QML using
  `engine.load(QUrl("qrc:/..."))`.

Guidelines:

- Keep the existing QML loading URLs working.
- Make sure the `PREFIX` in `qt_add_resources()` matches the `qrc:/...` URL in the C++ code.
- You may prioritize this pattern when migrating from an existing qmake / `.qrc` setup.

Example:

```cmake
qt_add_resources(MyLegacyQmlApp "qml_resources"
    PREFIX "/qt/qml/MyLegacyQmlApp"
    FILES
        Main.qml
)
```

```cpp
engine.load(QUrl(QStringLiteral("qrc:/qt/qml/MyLegacyQmlApp/Main.qml")));
```

## Pattern 28: Building a QML Module as a Library

Use case:

- Projects that package reusable QML components in a QML module separate from the main application.

Guidelines:

- Define reusable QML modules with `qt_add_library()` and `qt_add_qml_module()`.
- Link the application target to the QML module target.
- If multiple modules are output to the same directory, set `OUTPUT_DIRECTORY`
  as needed.

Example:

```cmake
qt_add_library(ReusableUi STATIC)

qt_add_qml_module(ReusableUi
    URI ReusableUi
    VERSION 1.0
    OUTPUT_DIRECTORY ReusableUi
    QML_FILES
        ReusableButton.qml
)

target_link_libraries(ReusableUi
    PRIVATE
        Qt6::Quick
)

target_link_libraries(MyQmlApp
    PRIVATE
        ReusableUi
)
```

## Pattern 29: Projects with Multiple QML Modules

Use case:

- Projects with QML modules that have distinct URIs, such as `AppTheme`,
  `AppComponents`, and the main application module.

Guidelines:

- Give each QML module its own target and URI.
- When defining multiple QML modules in the same build directory, set a distinct
  `OUTPUT_DIRECTORY` for each module based on its URI.
- Express dependencies between modules with `target_link_libraries()`.

Example:

```cmake
qt_add_library(AppThemeModule STATIC)
qt_add_qml_module(AppThemeModule
    URI AppTheme
    VERSION 1.0
    OUTPUT_DIRECTORY AppTheme
    QML_FILES
        ThemePalette.qml
)

qt_add_library(AppComponentsModule STATIC)
qt_add_qml_module(AppComponentsModule
    URI AppComponents
    VERSION 1.0
    OUTPUT_DIRECTORY AppComponents
    QML_FILES
        InfoCard.qml
)
target_link_libraries(AppComponentsModule
    PRIVATE
        AppThemeModule
)
```

## Pattern 30: QML Modules with C++ Types

Use case:

- Projects that include C++ types in a QML module and use them directly from QML.

Guidelines:

- Include the C++ types in the sources for `qt_add_executable()` or `qt_add_library()`.
- Use registration macros such as `QML_ELEMENT` in the headers.
- If you use `QML_ELEMENT`, include
  `<QtQmlIntegration/qqmlintegration.h>`.

Example:

```cmake
qt_add_executable(MyCppQmlModuleApp
    main.cpp
    counter.cpp
    counter.h
)

qt_add_qml_module(MyCppQmlModuleApp
    URI MyCppQmlModuleApp
    VERSION 1.0
    QML_FILES
        Main.qml
)
```

## Pattern 31: QML Applications with Tests

Use case:

- Projects that include both a QML application and tests for its C++ logic.

Guidelines:

- Move the logic under test into a separate library.
- Link both the QML application and the Qt Test target to that library.
- Use `enable_testing()` and `add_test()`.

Example:

```cmake
enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Quick Test)

qt_add_library(MyQmlAppCore
    formatter.cpp
    formatter.h
)
target_link_libraries(MyQmlAppCore
    PUBLIC
        Qt6::Core
)

qt_add_executable(MyQmlAppTest
    tst_formatter.cpp
)
target_link_libraries(MyQmlAppTest
    PRIVATE
        MyQmlAppCore
        Qt6::Test
)
add_test(NAME MyQmlAppTest COMMAND MyQmlAppTest)
```

## Pattern 32: Configuring install() for QML Applications

Use case:

- Projects that install the QML application executable.

Guidelines:

- Add `install()` only when instructed to do so.
- Specify `BUNDLE` for GUI applications and `RUNTIME` for regular executables.
- Add QML modules or Qt deployment steps when explicitly required.

Example:

```cmake
install(TARGETS MyQmlInstallApp
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)
```

## Pattern 33: QML Configuration for Versions Earlier Than Qt 6.3

Use case:

- Projects that explicitly support environments such as Qt 6.2, where it is
  harder to use `qt_standard_project_setup()` or newer QML module policies.

Guidelines:

- Use this pattern only when compatibility with versions earlier than Qt 6.3 is explicitly required.
- Set `CMAKE_AUTOMOC` and `CMAKE_AUTORCC` only as needed.
- As with existing `qrc:/...` loading, prefer a configuration that registers QML
  with `qt_add_resources()`.

Example:

```cmake
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

add_executable(MyQt62QmlApp
    main.cpp
)

qt_add_resources(MyQt62QmlApp "qml_resources"
    PREFIX "/qt/qml/MyQt62QmlApp"
    FILES
        Main.qml
)

target_link_libraries(MyQt62QmlApp
    PRIVATE
        Qt6::Quick
)
```

## Choosing Qt Modules

- Specify `Widgets` if you use QWidget.
- Specify `Gui` if you use `QGuiApplication`, images, fonts, or low-level GUI
  features.
- Specify `Core` if Qt Core alone is sufficient, for example if you only need classes
  such as QObject, QString, QFile, and QTimer.
- Specify `Quick` if you use `QQmlApplicationEngine` or Qt Quick.
- Also specify `QuickControls2` if you use Qt Quick Controls.
- Specify `Network` if you use networking features.
- Specify `Sql` if you use SQL.
- Specify `Test` if you use Qt Test.
- Specify `Concurrent` if you use `QtConcurrent`.
- Specify `OpenGLWidgets` if you use `QOpenGLWidget`.

## Listing Source Files

- List source files explicitly in small or new projects.
- If an existing project uses `file(GLOB ...)`, you may follow its existing
  convention.
- Before using `file(GLOB CONFIGURE_DEPENDS ...)`, make sure you understand how
  CMake reconfiguration behaves.
- You may list header files among the target's sources so they appear in the IDE,
  even if the build does not require them.

## Matching QML Loading Methods to CMake Configuration

- If you use `engine.loadFromModule("module", "Main")`, use
  `qt_add_qml_module()`.
- If you use `engine.load(QUrl("qrc:/..."))`, use
  `qt_add_resources()`.
- When changing only the CMake configuration for existing code, keep the loading URLs working.
- If QML has associated files such as images, fonts, or JSON, include them in
  `RESOURCES` for `qt_add_qml_module()` or in `FILES` for `qt_add_resources()`.

## Using External Libraries

- Add external dependencies other than Qt only when the user requests them or the
  existing project already depends on them.
- When a CMake package is available, generally use `find_package()` and imported
  targets.
- Specify dependencies for each target with `target_link_libraries()`.
- Avoid global include and link paths.

## Using FetchContent

- Use `FetchContent` only if the user explicitly asks you to fetch dependencies
  or the existing project already uses this approach.
- If the project already uses a package manager or submodules, give that approach priority.
- Before making a change that relies on fetching dependencies over the network, explain why the fetch is necessary.

## Post-Generation Checklist

- Verify that `cmake_minimum_required()` is present.
- Verify that `project()` is present and specifies the required languages.
- Verify that `find_package(Qt6 REQUIRED COMPONENTS ...)` includes the required
  Qt modules.
- Verify that `qt_standard_project_setup()` appears after the first
  `find_package(Qt6 ...)` call and before any target definitions.
- Verify that each target links to the required Qt imported targets.
- Verify that `WIN32_EXECUTABLE` and `MACOSX_BUNDLE` are set only for GUI applications.
- Verify that the QML loading method matches the CMake registration method.
- If there are test targets, verify that `enable_testing()` and `add_test()` are present.
