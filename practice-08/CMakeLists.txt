target_sources(practice_formats PRIVATE src/binaryfile.cpp)

qt_add_executable(practice08 WIN32 src/main.cpp)
target_link_libraries(practice08 PRIVATE Qt6::Widgets practice_formats)
