#include <vector>
#include <cassert>

#include "types.h"
#include "History.h"
#include "errors.h"

MoveRec History::get_last_move() const
{
    if (moves_.empty()) throw EmptyHistoryError("history is empty");
    return moves_[moves_.size()-1];
}

void History::add_rec_to_history(const MoveRec& move)
{
    moves_.push_back(move);
}

const std::vector<MoveRec>& History::moves() const
{
    return moves_;
}
