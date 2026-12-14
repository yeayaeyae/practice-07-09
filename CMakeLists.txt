cmake_minimum_required(VERSION 3.21)
project(QtFilePractices LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.3 REQUIRED COMPONENTS Widgets)

if(MSVC)
    add_compile_options(/utf-8)
endif()

if(NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
endif()

add_library(practice_formats STATIC)
target_link_libraries(practice_formats PUBLIC Qt6::Core)
target_include_directories(practice_formats PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_subdirectory(practice-07)
add_subdirectory(practice-08)
add_subdirectory(practice-09)

include(CTest)
if(BUILD_TESTING)
    add_executable(file_roundtrips tests/file_roundtrips.cpp)
    target_link_libraries(file_roundtrips PRIVATE practice_formats)
    add_test(NAME file_roundtrips COMMAND file_roundtrips)
endif()
