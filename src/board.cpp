#include "board.h"
#include <iostream>

Board::Board() {
    whiteMoves = 0;
    blackMoves = 0;

    enPassantSquare = 0;

    whiteCastleK = true; // can they castle queen / kingside yet?
    blackCastleK = true;
    whiteCastleQ = true;
    blackCastleQ = true;

    isWhite = true;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            pieces[i][j] = Piece::EMPTY;
        }
    }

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

Board::Board(std::string fen) {
    int rank = 0;
    int file = 0;
    for (char c : fen) {
        if (c == '/') {
            rank+=1;
        } else if (c == ' ') {

        }
    }
}

Piece Board::pieceAt(int rank, int file) { return pieces[rank][file];}
bool Board::sideToMove() {return isWhite;}

void Board::print() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            switch (pieces[i][j]) {
                case Piece::EMPTY:
                    std::cout << "..";
                    break;
                case Piece::WHITE_PAWN:
                    std::cout << "wP";
                    break;
                case Piece::WHITE_KNIGHT:
                    std::cout << "wN";
                    break;
                case Piece::WHITE_BISHOP:
                    std::cout << "wB";
                    break;
                case Piece::WHITE_ROOK:
                    std::cout << "wR";
                    break;
                case Piece::WHITE_QUEEN:
                    std::cout << "wQ";
                    break;
                case Piece::WHITE_KING:
                    std::cout << "wK";
                    break;
                case Piece::BLACK_PAWN:
                    std::cout << "bP";
                    break;
                case Piece::BLACK_KNIGHT:
                    std::cout << "bN";
                    break;
                case Piece::BLACK_BISHOP:
                    std::cout << "bB";
                    break;
                case Piece::BLACK_ROOK:
                    std::cout << "bR";
                    break;
                case Piece::BLACK_QUEEN:
                    std::cout << "bQ";
                    break;
                case Piece::BLACK_KING:
                    std::cout << "bK";
                    break;
            }
            std::cout << "  ";
        }
        std::cout << std::endl;
    }
}
