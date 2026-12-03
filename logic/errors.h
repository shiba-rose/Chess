#pragma once
#include <stdexcept>

struct ChessError : std::runtime_error {
    using std::runtime_error::runtime_error;
};
struct OutOfBoardError      : ChessError { using ChessError::ChessError; };
struct InvalidPositionError : ChessError { using ChessError::ChessError; };
struct MoveNotFoundError    : ChessError { using ChessError::ChessError; };
struct EmptyHistoryError    : ChessError { using ChessError::ChessError; };
struct FigureNotFoundError    : ChessError { using ChessError::ChessError; };
struct ImposibleTypeFigureError    : ChessError { using ChessError::ChessError; };
struct GameStatusError    : ChessError { using ChessError::ChessError; };

