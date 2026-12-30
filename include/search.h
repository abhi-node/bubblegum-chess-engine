#pragma once

#include <random>

#include "board.h"
#include "rules.h"

constexpr int INF = 2'000'000; // beyond any real score
inline long nodesSearched = 0; // positions visited, for bench

// Follows captures until the position is calm, then evaluates
int quiesce(const Board& board, int alpha, int beta);
int minimax(const Board& board, int depth); // slow but simple, checks alphaBeta in the tests
// alpha and beta are the scores white and black are already sure of.
// history changes during the search, but is put back before returning
int alphaBeta(const Board& board, int depth, int alpha, int beta, History& history);
// Needs at least one legal move. Without a history, it can't see repetitions of earlier positions
Move bestMove(const Board& board, int depth, std::mt19937& rng, History history = {});
