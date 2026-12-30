#include "search.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

#include "evaluate.h"
#include "rules.h"

static constexpr int MATE = 1'000'000;

// Best-looking captures first (biggest victim, then cheapest attacker), so more gets pruned
static void capturesFirst(const Board& board, std::vector<Move>& moves) {
    auto value = [&board](int rank, int file) {
        return std::abs(values[static_cast<int>(board.pieceAt(rank, file))]);
    };
    auto key = [&value](const Move& m) {
        int victim = value(m.toRank, m.toFile);
        if (victim == 0) return 0; // quiet moves keep their order, after the captures
        return 10 * victim - value(m.fromRank, m.fromFile);
    };
    std::stable_sort(moves.begin(), moves.end(), [&key](const Move& a, const Move& b) {
        return key(a) > key(b);
    });
}

// A pawn only changes file when it captures, which covers en passant
static bool isCapture(const Board& board, const Move& m) {
    Piece p = board.pieceAt(m.fromRank, m.fromFile);
    bool pawn = p == Piece::WHITE_PAWN || p == Piece::BLACK_PAWN;
    return board.pieceAt(m.toRank, m.toFile) != Piece::EMPTY || (pawn && m.fromFile != m.toFile);
}

int quiesce(const Board& board, int alpha, int beta) {
    nodesSearched++;
    bool white = board.sideToMove();
    bool check = inCheck(board, white);
    std::vector<Move> moves = generateMoves(board);
    if (moves.empty()) {
        if (!check) return 0; // stalemate
        return white ? -MATE : MATE;
    }

    int best = white ? -INF : INF;
    if (!check) { // in check there's no stopping, so every escape gets searched
        best = evaluate(board); // stand pat: nobody has to capture
        if (white) alpha = std::max(alpha, best);
        else beta = std::min(beta, best);
        if (alpha >= beta) return best;
        std::erase_if(moves, [&board](const Move& m) { return !isCapture(board, m); });
    }

    capturesFirst(board, moves);
    for (const Move& m : moves) {
        Board next = board;
        next.makeMove(m);
        int score = quiesce(next, alpha, beta);
        if (white) {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        } else {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (alpha >= beta) break;
    }
    return best;
}

int minimax(const Board& board, int depth) {
    if (depth == 0) return quiesce(board, -INF, INF);

    bool white = board.sideToMove();
    std::vector<Move> moves = generateMoves(board);
    if (moves.empty()) {
        if (!inCheck(board, white)) return 0; // stalemate
        // Depth left over means the mate came sooner, so it scores higher
        return white ? -(MATE + depth) : MATE + depth;
    }

    int best = white ? -INF : INF;
    for (const Move& m : moves) {
        Board next = board;
        next.makeMove(m);
        int score = minimax(next, depth - 1);
        best = white ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

int alphaBeta(const Board& board, int depth, int alpha, int beta, History& history) {
    if (isDraw(board, history)) return 0;
    if (depth == 0) return quiesce(board, alpha, beta);
    nodesSearched++;

    bool white = board.sideToMove();
    std::vector<Move> moves = generateMoves(board);
    if (moves.empty()) {
        if (!inCheck(board, white)) return 0; // stalemate
        // Depth left over means the mate came sooner, so it scores higher
        return white ? -(MATE + depth) : MATE + depth;
    }

    capturesFirst(board, moves);
    int best = white ? -INF : INF;
    for (const Move& m : moves) {
        Board next = board;
        next.makeMove(m);
        history.push_back(next.hash());
        int score = alphaBeta(next, depth - 1, alpha, beta, history);
        history.pop_back();
        if (white) {
            best = std::max(best, score);
            alpha = std::max(alpha, best); // the best white is sure of
        } else {
            best = std::min(best, score);
            beta = std::min(beta, best); // the best black is sure of
        }
        if (alpha >= beta) break; // one side already has something better elsewhere
    }
    return best;
}

Move bestMove(const Board& board, int depth, std::mt19937& rng, History history) {
    bool white = board.sideToMove();
    int best = white ? -INF : INF;
    std::vector<Move> moves = generateMoves(board);
    capturesFirst(board, moves);
    std::vector<Move> ties;
    for (const Move& m : moves) {
        Board next = board;
        next.makeMove(m);
        // The 1 keeps real ties: only strictly worse moves can be pruned
        int alpha = white ? best - 1 : -INF;
        int beta = white ? INF : best + 1;
        history.push_back(next.hash());
        int score = alphaBeta(next, depth - 1, alpha, beta, history);
        history.pop_back();
        if (white ? score > best : score < best) {
            best = score;
            ties.clear();
        }
        if (score == best) ties.push_back(m);
    }
    std::uniform_int_distribution<std::size_t> pick(0, ties.size() - 1);
    return ties[pick(rng)];
}
