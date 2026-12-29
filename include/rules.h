#pragma once

#include <vector>

#include "board.h"

std::vector<Move> generateMoves(const Board& board);
bool isLegal(const Board& board, const Move& m);
bool inCheck(const Board& board, bool white); // is this side's king attacked?
