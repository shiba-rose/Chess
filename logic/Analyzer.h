#pragma once

#include <vector>

#include "move.h"
#include "board.h"
#include "state.h"
#include "types.h"

// Интерфейс Анализатора

namespace Analyzer
{
    // Функции поиска хода

    // Возвращает корректный ход с c1 на c2
    // Если хода не существует кидает MoveNotFoundError
    Move get_correct_move(const Board&, const State&, Coord c1, Coord c2);

    // Возвращает все возможные ходы с c1
    // Может кидать InvalidPositionError, OutOfBoardError
    // GameStatusError, FigureNotFoundError
    std::vector<Move> get_legal_moves(const Board&, const State&, Coord c1);
    
    // Функции анализа позиции

    // Возвращает статус хода (нужны в MoveRec)
    // Board и State о применения Move
    std::vector<MoveStatus> get_move_status(const Board&, const State&, Move move);

    // Возвращает статус игры
    GameStatus get_game_status(const Board&, const State&);

    // Возвращает клетку короля цвета color
    // можеть кидать FigureNotFoundError если короля нет
    Coord get_king_cell(const Board& board, Color color);
}