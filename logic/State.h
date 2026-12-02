#pragma once

#include <vector>

#include "types.h"
#include "move.h"

struct State 
{
    Color               current_move = Color::White;
    GameStatus          status = GameStatus::InProgress;
    std::vector<Figure> captured_figures;      // для панели съеденных

    // рокировка: ходили ли король и ладьи (ладьи a и h различаются)
    bool white_king_moved = false, black_king_moved = false;
    bool white_rook_a_moved = false, white_rook_h_moved = false;
    bool black_rook_a_moved = false, black_rook_h_moved = false;

    // взятие на проходе: клетка, через которую только что прошла пешка
    Coord en_passant_target = {-1, -1};

    // ничья по длине партии: растёт после каждого полухода, при 300 будет Draw
    int ply_count = 0;
};

namespace StateManipulator
{
    void update_state(State& state, Move move);
}


