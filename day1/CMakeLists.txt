add_executable(Day1 main.cpp)

target_link_libraries(Day1 Utility)
target_include_directories(Day1 PUBLIC ${PROJECT_SOURCE_DIR}/utility)
