target_sources(practice_formats PRIVATE src/textfile.cpp)

qt_add_executable(practice07 WIN32 src/main.cpp)
target_link_libraries(practice07 PRIVATE Qt6::Widgets practice_formats)
