target_sources(practice_formats PRIVATE src/studentjson.cpp)

qt_add_executable(practice09 WIN32 src/main.cpp)
target_link_libraries(practice09 PRIVATE Qt6::Widgets practice_formats)
