cmake_minimum_required(VERSION 3.16)
project(qjs LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build tests" ON)
if (BUILD_TESTING)
    enable_testing()
endif()

find_package(Qt6 QUIET COMPONENTS Core Gui Qml)
if (Qt6_FOUND)
    set(QT_PACKAGE_PREFIX Qt6)
else()
    find_package(Qt5 REQUIRED COMPONENTS Core Gui Qml)
    set(QT_PACKAGE_PREFIX Qt5)
endif()

find_path(
    READLINE_INCLUDE_DIR
    NAMES readline/readline.h
    HINTS
        /opt/homebrew/opt/readline/include
        /usr/local/opt/readline/include
        /opt/local/include
)

find_library(
    READLINE_LIBRARY
    NAMES readline
    HINTS
        /opt/homebrew/opt/readline/lib
        /usr/local/opt/readline/lib
        /opt/local/lib
    REQUIRED
)

add_executable(qjs
    main.cpp
)

target_compile_features(qjs PRIVATE cxx_std_17)

if (READLINE_INCLUDE_DIR)
    target_include_directories(qjs PRIVATE ${READLINE_INCLUDE_DIR})
endif()

target_link_libraries(qjs PRIVATE
    ${QT_PACKAGE_PREFIX}::Core
    ${QT_PACKAGE_PREFIX}::Gui
    ${QT_PACKAGE_PREFIX}::Qml
    ${READLINE_LIBRARY}
)

set_target_properties(qjs PROPERTIES
    WIN32_EXECUTABLE FALSE
    MACOSX_BUNDLE FALSE
)

if (BUILD_TESTING)
    add_test(
        NAME qjs_integration
        COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_tests.sh $<TARGET_FILE:qjs> ${CMAKE_CURRENT_SOURCE_DIR}
    )
endif()
