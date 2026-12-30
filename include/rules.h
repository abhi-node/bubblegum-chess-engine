#pragma once

#include <cstdint>
#include <vector>

#include "board.h"

using History = std::vector<std::uint64_t>; // hash of every position in the game, current one last

std::vector<Move> generateMoves(const Board& board);
bool isLegal(const Board& board, const Move& m);
bool inCheck(const Board& board, bool white); // is this side's king attacked?
bool isDraw(const Board& board, const History& history); // 50-move rule or third repetition
