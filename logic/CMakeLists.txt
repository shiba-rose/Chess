add_library(chess_logic STATIC
    Analyzer.cpp
    Board.cpp
    BoardManipulator.cpp
    Game.cpp
    History.cpp
    State.cpp
)

target_include_directories(chess_logic PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)