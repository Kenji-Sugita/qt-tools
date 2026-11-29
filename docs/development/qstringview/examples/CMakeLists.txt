cmake_minimum_required(VERSION 3.16)

project(qstringview_examples LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_subdirectory(02_view_basics)
add_subdirectory(03_encoding_basics)
add_subdirectory(04_qstringview)
add_subdirectory(05_qlatin1stringview)
add_subdirectory(06_qutf8stringview)
add_subdirectory(07_qanystringview)
add_subdirectory(08_qbytearrayview)
add_subdirectory(09_comparison)
add_subdirectory(10_lifetime)
add_subdirectory(11_api_design)
add_subdirectory(12_practical_usage)
add_subdirectory(13_pitfalls)
add_subdirectory(14_related_types)
