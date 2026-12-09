#pragma once

#include <vector>

#include "types.h"
#include "move.h"


class History 
{
public:
    History() {}
    void add_rec_to_history(const MoveRec& move);

    MoveRec get_last_move() const;

    const std::vector<MoveRec>& moves() const;
private:
    std::vector<MoveRec> moves_ = {};
}; 