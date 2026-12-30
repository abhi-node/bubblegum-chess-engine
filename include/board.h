#pragma once

#include <string>

enum class Piece {
  EMPTY,

  WHITE_PAWN,
  WHITE_KNIGHT,
  WHITE_BISHOP,
  WHITE_ROOK,
  WHITE_QUEEN,
  WHITE_KING,

  BLACK_PAWN,
  BLACK_KNIGHT,
  BLACK_BISHOP,
  BLACK_ROOK,
  BLACK_QUEEN,
  BLACK_KING
};

struct Move {
    int fromRank;
    int fromFile;
    int toRank;
    int toFile;
    Piece promotion = Piece::EMPTY; // what a pawn turns into, EMPTY if it doesn't

    bool operator==(const Move&) const = default; // compares every field
};

char charFromPiece(Piece p); // FEN letter, '.' for empty

class Board {
private:
    Piece pieces[8][8];
    bool isWhite;
    bool whiteCastleQ;
    bool whiteCastleK;
    bool blackCastleQ;
    bool blackCastleK;
    int enPassantRank; // both -1 when there's no en passant square
    int enPassantFile;
    int halfmoveClock; // turns since the last pawn move or capture
    int fullmoveNumber; // starts at 1, goes up after black moves

public:
    Board();
    Board(std::string fen);

    // Written here, not in board.cpp, so the compiler can paste them in where they're used
    Piece pieceAt(int rank, int file) const { return pieces[rank][file]; }
    bool sideToMove() const { return isWhite; }
    bool isEnPassantSquare(int rank, int file) const;
    bool canCastle(bool white, bool kingside) const; // only the flag, not whether it's legal now
    void makeMove(const Move& m);
    void print();

};
