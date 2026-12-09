
#include "Board.h"
#include "types.h"
#include "move.h"

namespace BoardManipulator 
{

void apply(Board& board, const Move& move);

std::vector<Coord> get_changed_cells(const Board& b1, const Board& b2); 

}