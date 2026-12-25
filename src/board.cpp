#include "board.h"

Board::Board() {
    whiteMoves = 0;
    blackMoves = 0;

    enPassantSquare = 0;

    whiteCastleK = true; // can they castle queen / kingside yet?
    blackCastleK = true;
    whiteCastleQ = true;
    blackCastleQ = true;

    isWhite = true;

    pieces[0][0] = Piece::WHITE_ROOK; // a1 = 0, 0; , h8 = 7, 7
    pieces[0][1] = Piece::WHITE_KNIGHT;
    pieces[0][2] = Piece::WHITE_BISHOP;
    pieces[0][3] = Piece::WHITE_QUEEN;
    pieces[0][4] = Piece::WHITE_KING;
    pieces[0][5] = Piece::WHITE_BISHOP;
    pieces[0][6] = Piece::WHITE_KNIGHT;
    pieces[0][7] = Piece::WHITE_ROOK;

    pieces[1][0] = Piece::WHITE_PAWN;
    pieces[1][1] = Piece::WHITE_PAWN;
    pieces[1][2] = Piece::WHITE_PAWN;
    pieces[1][3] = Piece::WHITE_PAWN;
    pieces[1][4] = Piece::WHITE_PAWN;
    pieces[1][5] = Piece::WHITE_PAWN;
    pieces[1][6] = Piece::WHITE_PAWN;
    pieces[1][7] = Piece::WHITE_PAWN;

    pieces[7][0] = Piece::BLACK_ROOK; // a1 = 0, 0; , h8 = 7, 7
    pieces[7][1] = Piece::BLACK_KNIGHT;
    pieces[7][2] = Piece::BLACK_BISHOP;
    pieces[7][3] = Piece::BLACK_QUEEN;
    pieces[7][4] = Piece::BLACK_KING;
    pieces[7][5] = Piece::BLACK_BISHOP;
    pieces[7][6] = Piece::BLACK_KNIGHT;
    pieces[7][7] = Piece::BLACK_ROOK;

    pieces[6][0] = Piece::BLACK_PAWN;
    pieces[6][1] = Piece::BLACK_PAWN;
    pieces[6][2] = Piece::BLACK_PAWN;
    pieces[6][3] = Piece::BLACK_PAWN;
    pieces[6][4] = Piece::BLACK_PAWN;
    pieces[6][5] = Piece::BLACK_PAWN;
    pieces[6][6] = Piece::BLACK_PAWN;
    pieces[6][7] = Piece::BLACK_PAWN;
}
