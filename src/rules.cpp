#include "rules.h"

#include <algorithm>

static bool onBoard(int rank, int file) {
    return rank >= 0 && rank < 8 && file >= 0 && file < 8;
}

// Relies on the Piece enum order: white pieces together, then black
static bool belongsTo(Piece p, bool white) {
    if (white) return p >= Piece::WHITE_PAWN && p <= Piece::WHITE_KING;
    return p >= Piece::BLACK_PAWN && p <= Piece::BLACK_KING;
}

static void knightMoves(const Board& board, int rank, int file, std::vector<Move>& moves) {
    static constexpr int jumps[8][2] = {{2, 1}, {2, -1}, {-2, 1}, {-2, -1},
                                        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}};
    for (const auto& jump : jumps) {
        int r = rank + jump[0];
        int f = file + jump[1];
        if (!onBoard(r, f)) continue;
        if (belongsTo(board.pieceAt(r, f), board.sideToMove())) continue;
        moves.push_back({rank, file, r, f});
    }
}

static void kingMoves(const Board& board, int rank, int file, std::vector<Move>& moves) {
    static constexpr int jumps[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    for (const auto& jump : jumps) {
        int r = rank + jump[0];
        int f = file + jump[1];
        if (!onBoard(r, f)) continue;
        if (belongsTo(board.pieceAt(r, f), board.sideToMove())) continue;
        moves.push_back({rank, file, r, f});
    }
}

// TODO: drop moves that leave our own king attacked, once all the pieces are in
std::vector<Move> generateMoves(const Board& board) {
    std::vector<Move> moves;
    for (int r = 0; r < 8; r++) {
        for (int f = 0; f < 8; f++) {
            Piece p = board.pieceAt(r, f);
            if (!belongsTo(p, board.sideToMove())) continue;
            switch (p) {
                case Piece::WHITE_KNIGHT:
                case Piece::BLACK_KNIGHT:
                    knightMoves(board, r, f, moves);
                    break;
                case Piece::WHITE_KING:
                case Piece::BLACK_KING:
                    kingMoves(board, r, f, moves);
                    break;
                default: break; // other pieces come later
            }
        }
    }

    return moves;
}

bool isLegal(const Board& board, const Move& m) {
    std::vector<Move> moves = generateMoves(board);
    return std::find(moves.begin(), moves.end(), m) != moves.end();
}
