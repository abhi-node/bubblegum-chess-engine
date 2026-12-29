#pragma once

#include <random>

#include "board.h"

int evaluate(const Board& board); // positive is good for white
int minimax(const Board& board, int depth);
Move bestMove(const Board& board, int depth, std::mt19937& rng); // needs at least one legal move
