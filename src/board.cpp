#include "board.h"
#include <cstdlib>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>

// Zobrist hashing: every fact about a position gets a random number, and a
// position's hash is all of its facts XORed together
struct HashNumbers {
    std::uint64_t pieces[13][8][8] = {}; // [piece][rank][file], EMPTY stays 0
    std::uint64_t blackToMove;
    std::uint64_t castling[4];
    std::uint64_t enPassant[8]; // one per file

    HashNumbers() {
        std::mt19937_64 rng(2026); // fixed seed, so hashes are the same every run
        for (int p = 1; p < 13; p++) {
            for (auto& rank : pieces[p]) {
                for (std::uint64_t& number : rank) number = rng();
            }
        }
        blackToMove = rng();
        for (std::uint64_t& number : castling) number = rng();
        for (std::uint64_t& number : enPassant) number = rng();
    }
};
static const HashNumbers numbers;

Board::Board() {
    halfmoveClock = 0;
    fullmoveNumber = 1;

    enPassantRank = -1;
    enPassantFile = -1;

    whiteKingRank = 0; // e1
    whiteKingFile = 4;
    blackKingRank = 7; // e8
    blackKingFile = 4;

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

    positionHash = hashFromScratch();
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

char charFromPiece(Piece p) {
    // same order as the Piece enum
    return ".PNBRQKpnbrqk"[static_cast<int>(p)];
}

Board::Board(std::string fen) {
    // Pieces: everything up to the first space
    int rank = 7; // FEN starts at rank 8
    int file = 0;
    std::size_t i = 0;
    whiteKingRank = whiteKingFile = blackKingRank = blackKingFile = -1;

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
            pieces[rank][file] = pieceFromChar(c);
            if (c == 'K') {
                whiteKingRank = rank;
                whiteKingFile = file;
            } else if (c == 'k') {
                blackKingRank = rank;
                blackKingFile = file;
            }
            file++;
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

    positionHash = hashFromScratch();
}

bool Board::isEnPassantSquare(int rank, int file) const {
    return rank == enPassantRank && file == enPassantFile;
}

bool Board::canCastle(bool white, bool kingside) const {
    if (white) return kingside ? whiteCastleK : whiteCastleQ;
    return kingside ? blackCastleK : blackCastleQ;
}

std::uint64_t Board::stateHash() const {
    std::uint64_t hash = 0;
    if (!isWhite) hash ^= numbers.blackToMove;
    if (whiteCastleK) hash ^= numbers.castling[0];
    if (whiteCastleQ) hash ^= numbers.castling[1];
    if (blackCastleK) hash ^= numbers.castling[2];
    if (blackCastleQ) hash ^= numbers.castling[3];

    // En passant only counts if a pawn is there to take it
    if (enPassantRank != -1) {
        Piece pawn = isWhite ? Piece::WHITE_PAWN : Piece::BLACK_PAWN;
        int pawnRank = isWhite ? enPassantRank - 1 : enPassantRank + 1;
        bool left = enPassantFile > 0 && pieces[pawnRank][enPassantFile - 1] == pawn;
        bool right = enPassantFile < 7 && pieces[pawnRank][enPassantFile + 1] == pawn;
        if (left || right) hash ^= numbers.enPassant[enPassantFile];
    }
    return hash;
}

std::uint64_t Board::hashFromScratch() const {
    std::uint64_t hash = stateHash();
    for (int r = 0; r < 8; r++) {
        for (int f = 0; f < 8; f++) hash ^= numbers.pieces[static_cast<int>(pieces[r][f])][r][f];
    }
    return hash;
}

void Board::put(int rank, int file, Piece p) {
    positionHash ^= numbers.pieces[static_cast<int>(pieces[rank][file])][rank][file]; // off
    pieces[rank][file] = p;
    positionHash ^= numbers.pieces[static_cast<int>(p)][rank][file]; // on
}

void Board::makeMove(const Move& m) {
    positionHash ^= stateHash(); // old turn, castling and en passant off, new ones on at the end

    Piece p = pieces[m.fromRank][m.fromFile];
    bool isPawn = p == Piece::WHITE_PAWN || p == Piece::BLACK_PAWN;
    bool capture = pieces[m.toRank][m.toFile] != Piece::EMPTY; // en passant is a pawn move anyway

    // En passant: the captured pawn is beside us, not on the square we land on
    if (isPawn && isEnPassantSquare(m.toRank, m.toFile))
        put(m.fromRank, m.toFile, Piece::EMPTY);

    put(m.fromRank, m.fromFile, Piece::EMPTY);
    put(m.toRank, m.toFile, m.promotion == Piece::EMPTY ? p : m.promotion);

    if (p == Piece::WHITE_KING) {
        whiteKingRank = m.toRank;
        whiteKingFile = m.toFile;
    } else if (p == Piece::BLACK_KING) {
        blackKingRank = m.toRank;
        blackKingFile = m.toFile;
    }

    // Castling: the king jumps two files, so bring the rook to the square it crossed
    bool isKing = p == Piece::WHITE_KING || p == Piece::BLACK_KING;
    if (isKing && std::abs(m.toFile - m.fromFile) == 2) {
        int rookFrom = m.toFile > m.fromFile ? 7 : 0;
        int rookTo = (m.fromFile + m.toFile) / 2;
        put(m.fromRank, rookTo, pieces[m.fromRank][rookFrom]);
        put(m.fromRank, rookFrom, Piece::EMPTY);
    }

    // Any move from or to these squares means that king or rook has moved or been captured
    auto touches = [&m](int rank, int file) {
        return (m.fromRank == rank && m.fromFile == file) || (m.toRank == rank && m.toFile == file);
    };
    if (touches(0, 4) || touches(0, 7)) whiteCastleK = false;
    if (touches(0, 4) || touches(0, 0)) whiteCastleQ = false;
    if (touches(7, 4) || touches(7, 7)) blackCastleK = false;
    if (touches(7, 4) || touches(7, 0)) blackCastleQ = false;

    // The chance only lasts one turn: clear it, then mark it again after a double push
    enPassantRank = -1;
    enPassantFile = -1;
    if (isPawn && std::abs(m.toRank - m.fromRank) == 2) {
        enPassantRank = (m.fromRank + m.toRank) / 2;
        enPassantFile = m.fromFile;
    }

    halfmoveClock = isPawn || capture ? 0 : halfmoveClock + 1;
    if (!isWhite) fullmoveNumber++; // black just moved
    isWhite = !isWhite;
    positionHash ^= stateHash();
}

void Board::print() {
    for (int i = 7; i >= 0; i--) { // rank 8 at the top
        std::cout << i + 1 << "  ";
        for (int j = 0; j < 8; j++) {
            std::cout << charFromPiece(pieces[i][j]) << ' ';
        }
        std::cout << std::endl;
    }

    std::cout << "\n   ";
    for (int j = 0; j < 8; j++) {
        std::cout << static_cast<char>('a' + j) << ' ';
    }
    std::cout << "\n\n";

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
