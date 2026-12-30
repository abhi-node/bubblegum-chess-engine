#pragma once

#include <cstdint>
#include <string>

enum class Piece : std::uint8_t { // one byte each, so copying a board is cheap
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
    int whiteKingRank; // all -1 when there's no king, only in test positions
    int whiteKingFile;
    int blackKingRank;
    int blackKingFile;
    int halfmoveClock; // plies since the last pawn move or capture
    int fullmoveNumber; // starts at 1, goes up after black moves
    std::uint64_t positionHash;

    void put(int rank, int file, Piece p); // changes a square and the hash together
    std::uint64_t stateHash() const; // turn, castling and en passant

public:
    Board();
    Board(std::string fen);

    // Written here, not in board.cpp, so the compiler can paste them in where they're used
    Piece pieceAt(int rank, int file) const { return pieces[rank][file]; }
    bool sideToMove() const { return isWhite; }
    int kingRank(bool white) const { return white ? whiteKingRank : blackKingRank; }
    int kingFile(bool white) const { return white ? whiteKingFile : blackKingFile; }
    int halfmoves() const { return halfmoveClock; } // plies since the last pawn move or capture
    bool isEnPassantSquare(int rank, int file) const;
    bool canCastle(bool white, bool kingside) const; // only the flag, not whether it's legal now
    std::uint64_t hash() const { return positionHash; } // same position, same number
    std::uint64_t hashFromScratch() const; // slow, sets up the hash and checks it in the tests
    void makeMove(const Move& m);
    void print();

};
