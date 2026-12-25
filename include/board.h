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


class Board {
private:
    Piece pieces[8][8];
    bool isWhite;
    bool whiteCastleQ;
    bool whiteCastleK;
    bool blackCastleQ;
    bool blackCastleK;
    int enPassantSquare;
    int whiteMoves;
    int blackMoves;

public:
    Board();
    Board(std::string fen);

    Piece pieceAt(int rank, int file);
    bool sideToMove();
    void print();

};
