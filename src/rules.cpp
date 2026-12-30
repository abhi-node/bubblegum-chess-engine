#include "rules.h"

#include <algorithm>

static constexpr int knightJumps[8][2] = {{2, 1}, {2, -1}, {-2, 1}, {-2, -1},
                                          {1, 2}, {1, -2}, {-1, 2}, {-1, -2}};

// Straight, then diagonal
static constexpr int directions[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1},
                                         {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

static bool onBoard(int rank, int file) {
    return rank >= 0 && rank < 8 && file >= 0 && file < 8;
}

// Relies on the Piece enum order: white pieces together, then black
static bool belongsTo(Piece p, bool white) {
    if (white) return p >= Piece::WHITE_PAWN && p <= Piece::WHITE_KING;
    return p >= Piece::BLACK_PAWN && p <= Piece::BLACK_KING;
}

static void knightMoves(const Board& board, int rank, int file, std::vector<Move>& moves) {
    for (const auto& jump : knightJumps) {
        int r = rank + jump[0];
        int f = file + jump[1];
        if (!onBoard(r, f)) continue;
        if (belongsTo(board.pieceAt(r, f), board.sideToMove())) continue;
        moves.push_back({rank, file, r, f});
    }
}

static void kingMoves(const Board& board, int rank, int file, std::vector<Move>& moves) {
    for (const auto& jump : directions) {
        int r = rank + jump[0];
        int f = file + jump[1];
        if (!onBoard(r, f)) continue;
        if (belongsTo(board.pieceAt(r, f), board.sideToMove())) continue;
        moves.push_back({rank, file, r, f});
    }
}

static void slidingMoves(const Board& board, int rank, int file, bool straight, bool diagonal,
                         std::vector<Move>& moves) {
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

// Adds one move, or four on the last rank: one for each piece to promote to
static void addPawnMove(Move m, bool white, std::vector<Move>& moves) {
    static constexpr Piece whiteChoices[] = {Piece::WHITE_QUEEN, Piece::WHITE_ROOK,
                                             Piece::WHITE_BISHOP, Piece::WHITE_KNIGHT};
    static constexpr Piece blackChoices[] = {Piece::BLACK_QUEEN, Piece::BLACK_ROOK,
                                             Piece::BLACK_BISHOP, Piece::BLACK_KNIGHT};
    if (m.toRank != 0 && m.toRank != 7) {
        moves.push_back(m);
        return;
    }
    for (Piece choice : white ? whiteChoices : blackChoices) {
        m.promotion = choice;
        moves.push_back(m);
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
        addPawnMove({rank, file, next, file}, white, moves);
        if (rank == startRank && board.pieceAt(rank + 2 * dir, file) == Piece::EMPTY)
            moves.push_back({rank, file, rank + 2 * dir, file});
    }

    // Diagonals only when there's an enemy to take, or the en passant square
    for (int side : {-1, 1}) {
        int f = file + side;
        if (!onBoard(next, f)) continue;
        if (belongsTo(board.pieceAt(next, f), !white) || board.isEnPassantSquare(next, f))
            addPawnMove({rank, file, next, f}, white, moves);
    }
}

// Stand on a square and look outwards for each kind of attacker
static bool isAttacked(const Board& board, int rank, int file, bool byWhite) {
    Piece pawn = byWhite ? Piece::WHITE_PAWN : Piece::BLACK_PAWN;
    Piece knight = byWhite ? Piece::WHITE_KNIGHT : Piece::BLACK_KNIGHT;
    Piece bishop = byWhite ? Piece::WHITE_BISHOP : Piece::BLACK_BISHOP;
    Piece rook = byWhite ? Piece::WHITE_ROOK : Piece::BLACK_ROOK;
    Piece queen = byWhite ? Piece::WHITE_QUEEN : Piece::BLACK_QUEEN;
    Piece king = byWhite ? Piece::WHITE_KING : Piece::BLACK_KING;

    for (const auto& jump : knightJumps) {
        int r = rank + jump[0];
        int f = file + jump[1];
        if (onBoard(r, f) && board.pieceAt(r, f) == knight) return true;
    }

    for (const auto& dir : directions) {
        bool isDiagonal = dir[0] != 0 && dir[1] != 0;
        int r = rank + dir[0];
        int f = file + dir[1];
        if (onBoard(r, f) && board.pieceAt(r, f) == king) return true;

        // Walk to the first piece in this direction
        while (onBoard(r, f) && board.pieceAt(r, f) == Piece::EMPTY) {
            r += dir[0];
            f += dir[1];
        }
        if (!onBoard(r, f)) continue;
        Piece p = board.pieceAt(r, f);
        if (p == queen || p == (isDiagonal ? bishop : rook)) return true;
    }

    // White pawns attack upwards, so one attacking us is a rank below
    int pawnRank = byWhite ? rank - 1 : rank + 1;
    for (int side : {-1, 1}) {
        if (onBoard(pawnRank, file + side) && board.pieceAt(pawnRank, file + side) == pawn)
            return true;
    }
    return false;
}

// The square the king lands on is checked in generateMoves, like any other move
static void castlingMoves(const Board& board, int rank, int file, std::vector<Move>& moves) {
    bool white = board.sideToMove();
    if (isAttacked(board, rank, file, !white)) return; // can't castle out of check

    if (board.canCastle(white, true) && board.pieceAt(rank, 5) == Piece::EMPTY &&
        board.pieceAt(rank, 6) == Piece::EMPTY && !isAttacked(board, rank, 5, !white))
        moves.push_back({rank, file, rank, 6});

    // The b-file square only has to be empty, since the king doesn't cross it
    if (board.canCastle(white, false) && board.pieceAt(rank, 1) == Piece::EMPTY &&
        board.pieceAt(rank, 2) == Piece::EMPTY && board.pieceAt(rank, 3) == Piece::EMPTY &&
        !isAttacked(board, rank, 3, !white))
        moves.push_back({rank, file, rank, 2});
}

bool inCheck(const Board& board, bool white) {
    int rank = board.kingRank(white);
    return rank != -1 && isAttacked(board, rank, board.kingFile(white), !white);
}

// Walk out from the king: our own piece, then an enemy slider behind it, means a pin
static void findPinned(const Board& board, bool white, bool pinned[8][8]) {
    int rank = board.kingRank(white);
    int file = board.kingFile(white);
    if (rank == -1) return;

    Piece bishop = white ? Piece::BLACK_BISHOP : Piece::WHITE_BISHOP;
    Piece rook = white ? Piece::BLACK_ROOK : Piece::WHITE_ROOK;
    Piece queen = white ? Piece::BLACK_QUEEN : Piece::WHITE_QUEEN;

    for (const auto& dir : directions) {
        bool isDiagonal = dir[0] != 0 && dir[1] != 0;
        int mineRank = -1; // our first piece in this direction, -1 if none yet
        int mineFile = -1;
        for (int r = rank + dir[0], f = file + dir[1]; onBoard(r, f); r += dir[0], f += dir[1]) {
            Piece p = board.pieceAt(r, f);
            if (p == Piece::EMPTY) continue;
            if (belongsTo(p, white)) {
                if (mineRank != -1) break; // two of ours in the way, so no pin
                mineRank = r;
                mineFile = f;
                continue;
            }
            if (mineRank != -1 && (p == queen || p == (isDiagonal ? bishop : rook)))
                pinned[mineRank][mineFile] = true;
            break;
        }
    }
}

// Where every piece could go, ignoring king safety
static std::vector<Move> allMoves(const Board& board) {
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
                    castlingMoves(board, r, f, moves);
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

std::vector<Move> generateMoves(const Board& board) {
    bool white = board.sideToMove();
    bool check = inCheck(board, white);
    bool pinned[8][8] = {};
    findPinned(board, white, pinned);

    auto exposesKing = [&](const Move& m) {
        Piece p = board.pieceAt(m.fromRank, m.fromFile);
        bool king = p == Piece::WHITE_KING || p == Piece::BLACK_KING;
        bool pawn = p == Piece::WHITE_PAWN || p == Piece::BLACK_PAWN;
        bool enPassant = pawn && board.isEnPassantSquare(m.toRank, m.toFile);
        // Nothing else can open a line to the king
        if (!check && !king && !enPassant && !pinned[m.fromRank][m.fromFile]) return false;

        Board copy = board;
        copy.makeMove(m);
        return inCheck(copy, white);
    };
    std::vector<Move> moves = allMoves(board);
    std::erase_if(moves, exposesKing);
    return moves;
}

bool isLegal(const Board& board, const Move& m) {
    std::vector<Move> moves = generateMoves(board);
    return std::find(moves.begin(), moves.end(), m) != moves.end();
}

bool isDraw(const Board& board, const History& history) {
    if (board.halfmoves() >= 100) { // checkmate on the last move still wins
        return !inCheck(board, board.sideToMove()) || !generateMoves(board).empty();
    }

    // Nothing from before the last capture or pawn move can come back
    int newest = static_cast<int>(history.size()) - 1;
    int oldest = std::max(0, newest - board.halfmoves());
    int seen = 0;
    for (int i = newest; i >= oldest; i--) {
        if (history[static_cast<std::size_t>(i)] == board.hash()) seen++;
    }
    return seen >= 3;
}
