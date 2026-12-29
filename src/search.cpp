#include "search.h"

#include <algorithm>
#include <vector>

#include "rules.h"

static constexpr int MATE = 1'000'000;
static constexpr int INF = 2'000'000; // worse than any real score

// In hundredths of a pawn, same order as the Piece enum
static constexpr int values[] = {0, 100, 300, 300, 500, 900, 0,
                                 -100, -300, -300, -500, -900, 0};

int evaluate(const Board& board) {
    int score = 0;
    for (int r = 0; r < 8; r++) {
        for (int f = 0; f < 8; f++) score += values[static_cast<int>(board.pieceAt(r, f))];
    }
    return score;
}

int minimax(const Board& board, int depth) {
    bool white = board.sideToMove();
    std::vector<Move> moves = generateMoves(board);
    if (moves.empty()) {
        if (!inCheck(board, white)) return 0; // stalemate
        // Depth left over means the mate came sooner, so it scores higher
        return white ? -(MATE + depth) : MATE + depth;
    }
    if (depth == 0) return evaluate(board);

    int best = white ? -INF : INF;
    for (const Move& m : moves) {
        Board next = board;
        next.makeMove(m);
        int score = minimax(next, depth - 1);
        best = white ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

Move bestMove(const Board& board, int depth, std::mt19937& rng) {
    bool white = board.sideToMove();
    int best = white ? -INF : INF;
    std::vector<Move> ties;
    for (const Move& m : generateMoves(board)) {
        Board next = board;
        next.makeMove(m);
        int score = minimax(next, depth - 1);
        if (white ? score > best : score < best) {
            best = score;
            ties.clear();
        }
        if (score == best) ties.push_back(m);
    }
    std::uniform_int_distribution<std::size_t> pick(0, ties.size() - 1);
    return ties[pick(rng)];
}
