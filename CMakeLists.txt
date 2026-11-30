cmake_minimum_required(VERSION 3.21)
project(QtFilePractices LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.3 REQUIRED COMPONENTS Widgets)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(practice_formats STATIC
    practice07/textfile.cpp
    practice08/binaryfile.cpp
    practice09/studentjson.cpp
)
target_link_libraries(practice_formats PUBLIC Qt6::Core)
target_include_directories(practice_formats PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

foreach(practice IN ITEMS 07 08 09)
    qt_add_executable(practice${practice} WIN32 practice${practice}/main.cpp)
    target_link_libraries(practice${practice} PRIVATE Qt6::Widgets practice_formats)
endforeach()

include(CTest)
if(BUILD_TESTING)
    add_executable(file_roundtrips tests/file_roundtrips.cpp)
    target_link_libraries(file_roundtrips PRIVATE practice_formats)
    add_test(NAME file_roundtrips COMMAND file_roundtrips)
endif()
