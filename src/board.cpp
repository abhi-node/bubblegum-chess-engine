#include "board.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

Board::Board() {
    halfmoveClock = 0;
    fullmoveNumber = 1;

    enPassantRank = -1;
    enPassantFile = -1;

    whiteCastleK = true; // do they have the ability to castle this way in the game? False if castled, rook gone, or king moved.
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

// static: only visible in this file
static Piece pieceFromChar(char c) {
    switch (c) {
        case 'P': return Piece::WHITE_PAWN;
        case 'N': return Piece::WHITE_KNIGHT;
        case 'B': return Piece::WHITE_BISHOP;
        case 'R': return Piece::WHITE_ROOK;
        case 'Q': return Piece::WHITE_QUEEN;
        case 'K': return Piece::WHITE_KING;
        case 'p': return Piece::BLACK_PAWN;
        case 'n': return Piece::BLACK_KNIGHT;
        case 'b': return Piece::BLACK_BISHOP;
        case 'r': return Piece::BLACK_ROOK;
        case 'q': return Piece::BLACK_QUEEN;
        case 'k': return Piece::BLACK_KING;
        default: throw std::invalid_argument("FEN: unknown piece");
    }
}

Board::Board(std::string fen) {
    // Pieces: everything up to the first space
    int rank = 7; // FEN starts at rank 8
    int file = 0;
    std::size_t i = 0;

    for (; i < fen.size() && fen[i] != ' '; i++) {
        char c = fen[i];
        if (c == '/') {
            if (file != 8 || rank == 0) throw std::invalid_argument("FEN: bad rank");
            rank--;
            file = 0;
        } else if (c >= '1' && c <= '8') {
            int count = c - '0';
            if (file + count > 8) throw std::invalid_argument("FEN: rank too long");
            for (int n = 0; n < count; n++) pieces[rank][file++] = Piece::EMPTY;
        } else {
            if (file == 8) throw std::invalid_argument("FEN: rank too long");
            pieces[rank][file++] = pieceFromChar(c);
        }
    }
    if (rank != 0 || file != 8) throw std::invalid_argument("FEN: board incomplete");

    // Everything after the pieces, split on spaces
    std::istringstream rest(fen.substr(i));
    std::string turn, castling, enPassant;
    if (!(rest >> turn >> castling >> enPassant >> halfmoveClock >> fullmoveNumber))
        throw std::invalid_argument("FEN: missing or bad fields");

    if (turn != "w" && turn != "b") throw std::invalid_argument("FEN: bad turn");
    isWhite = (turn == "w");

    whiteCastleK = whiteCastleQ = blackCastleK = blackCastleQ = false;
    if (castling != "-") {
        for (char c : castling) {
            switch (c) {
                case 'K': whiteCastleK = true; break;
                case 'Q': whiteCastleQ = true; break;
                case 'k': blackCastleK = true; break;
                case 'q': blackCastleQ = true; break;
                default: throw std::invalid_argument("FEN: bad castling");
            }
        }
    }

    enPassantRank = -1;
    enPassantFile = -1;
    if (enPassant != "-") {
        if (enPassant.size() != 2 || enPassant[0] < 'a' || enPassant[0] > 'h' ||
            (enPassant[1] != '3' && enPassant[1] != '6'))
            throw std::invalid_argument("FEN: bad en passant square");
        enPassantFile = enPassant[0] - 'a';
        enPassantRank = enPassant[1] - '1';
    }

    if (halfmoveClock < 0 || fullmoveNumber < 1)
        throw std::invalid_argument("FEN: bad move counters");
}

Piece Board::pieceAt(int rank, int file) { return pieces[rank][file];}
bool Board::sideToMove() {return isWhite;}

void Board::print() {
    for (int i = 7; i >= 0; i--) { // rank 8 at the top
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

    std::cout << (isWhite ? "white" : "black") << " to move, castling ";
    if (whiteCastleK) std::cout << 'K';
    if (whiteCastleQ) std::cout << 'Q';
    if (blackCastleK) std::cout << 'k';
    if (blackCastleQ) std::cout << 'q';
    if (!whiteCastleK && !whiteCastleQ && !blackCastleK && !blackCastleQ) std::cout << '-';

    std::cout << ", en passant ";
    if (enPassantFile == -1) std::cout << '-';
    else std::cout << static_cast<char>('a' + enPassantFile) << enPassantRank + 1;

    std::cout << ", halfmove " << halfmoveClock << ", move " << fullmoveNumber << std::endl;
}
