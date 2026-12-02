cmake_minimum_required(VERSION 3.16)
project(ChessLogic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Таргет 1: библиотека с логикой
add_library(chess_logic STATIC
    Board.cpp
    Analyzer.cpp 
    Game.cpp 
    History.cpp
    BoardManipulator.cpp
    State.cpp
)
target_include_directories(chess_logic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Таргет 2: тестовый запуск (в init_for_tests.cpp должен быть main)
add_executable(analyzer_test analyzer_test.cpp)
target_link_libraries(analyzer_test PRIVATE chess_logic)

# включить после исправления слоя с состоянием:
# target_compile_definitions(analyzer_test PRIVATE ANALYZER_LOGIC_TESTS)

# Предупреждения
if(MSVC)
    target_compile_options(chess_logic PRIVATE /W4)
    target_compile_options(analyzer_test PRIVATE /W4)
else()
    target_compile_options(chess_logic PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(analyzer_test PRIVATE -Wall -Wextra -Wpedantic)
endif()