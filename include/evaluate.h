#pragma once

#include "board.h"

// In hundredths of a pawn, same order as the Piece enum
inline constexpr int values[] = {0, 100, 300, 300, 500, 900, 0,
                                 -100, -300, -300, -500, -900, 0};

int evaluate(const Board& board); // positive is good for white
