#pragma once

#include <vector>

#include "board.h"

std::vector<Move> generateMoves(const Board& board);
bool isLegal(const Board& board, const Move& m);
