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

static void slidingMoves(const Board& board, int rank, int file, bool straight, bool diagonal,
                         std::vector<Move>& moves) {
    static constexpr int directions[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1},
                                             {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    for (const auto& dir : directions) {
        bool isDiagonal = dir[0] != 0 && dir[1] != 0;
        if (isDiagonal && !diagonal) continue;
        if (!isDiagonal && !straight) continue;

        int r = rank + dir[0];
        int f = file + dir[1];
        while (onBoard(r, f)) {
            Piece target = board.pieceAt(r, f);
            if (belongsTo(target, board.sideToMove())) break; // own piece: stop before it
            moves.push_back({rank, file, r, f});
            if (target != Piece::EMPTY) break; // enemy: capture, then stop
            r += dir[0];
            f += dir[1];
        }
    }
}

static void pawnMoves(const Board& board, int rank, int file, std::vector<Move>& moves) {
    bool white = board.sideToMove();
    int dir = white ? 1 : -1;
    int startRank = white ? 1 : 6;
    int next = rank + dir;
    if (!onBoard(next, file)) return;

    // Two squares only if one square is clear too, so pawns can't jump
    if (board.pieceAt(next, file) == Piece::EMPTY) {
        moves.push_back({rank, file, next, file});
        if (rank == startRank && board.pieceAt(rank + 2 * dir, file) == Piece::EMPTY)
            moves.push_back({rank, file, rank + 2 * dir, file});
    }

    // Diagonals only when there's an enemy to take
    for (int side : {-1, 1}) {
        int f = file + side;
        if (onBoard(next, f) && belongsTo(board.pieceAt(next, f), !white))
            moves.push_back({rank, file, next, f});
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
                case Piece::WHITE_ROOK:
                case Piece::BLACK_ROOK:
                    slidingMoves(board, r, f, true, false, moves);
                    break;
                case Piece::WHITE_BISHOP:
                case Piece::BLACK_BISHOP:
                    slidingMoves(board, r, f, false, true, moves);
                    break;
                case Piece::WHITE_QUEEN:
                case Piece::BLACK_QUEEN:
                    slidingMoves(board, r, f, true, true, moves);
                    break;
                case Piece::WHITE_PAWN:
                case Piece::BLACK_PAWN:
                    pawnMoves(board, r, f, moves);
                    break;
                case Piece::EMPTY: break;
            }
        }
    }

    return moves;
}

bool isLegal(const Board& board, const Move& m) {
    std::vector<Move> moves = generateMoves(board);
    return std::find(moves.begin(), moves.end(), m) != moves.end();
}
