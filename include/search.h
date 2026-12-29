#pragma once

#include <random>

#include "board.h"

constexpr int INF = 2'000'000; // beyond any real score
inline long nodesSearched = 0; // positions visited, for bench

// Follows captures until the position is calm, then evaluates
int quiesce(const Board& board, int alpha, int beta);
int minimax(const Board& board, int depth); // slow but simple, checks alphaBeta in the tests
// alpha and beta are the scores white and black are already sure of
int alphaBeta(const Board& board, int depth, int alpha, int beta);
Move bestMove(const Board& board, int depth, std::mt19937& rng); // needs at least one legal move
