#include <vector>
#include <cassert>

#include "types.h"
#include "History.h"
#include "move.h"
#include "errors.h"

MoveRec History::get_last_move() const
{
    if (moves_.empty()) throw EmptyHistoryError("history is empty");
    return moves_[moves_.size()-1];
}

void History::set_history(const std::vector<MoveRec>& moves)
{
    moves_ = moves;
}