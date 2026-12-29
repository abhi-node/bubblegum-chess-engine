#include "evaluate.h"

#include <cstdlib>

// Bonus for each square, from white's side with rank 8 on top
static constexpr int tables[5][8][8] = {
    { // pawn
        {  0,   0,   0,   0,   0,   0,   0,   0},
        { 50,  50,  50,  50,  50,  50,  50,  50},
        { 10,  10,  20,  30,  30,  20,  10,  10},
        {  5,   5,  10,  25,  25,  10,   5,   5},
        {  0,   0,   0,  20,  20,   0,   0,   0},
        {  5,  -5, -10,   0,   0, -10,  -5,   5},
        {  5,  10,  10, -20, -20,  10,  10,   5},
        {  0,   0,   0,   0,   0,   0,   0,   0},
    },
    { // knight
        {-50, -40, -30, -30, -30, -30, -40, -50},
        {-40, -20,   0,   0,   0,   0, -20, -40},
        {-30,   0,  10,  15,  15,  10,   0, -30},
        {-30,   5,  15,  20,  20,  15,   5, -30},
        {-30,   0,  15,  20,  20,  15,   0, -30},
        {-30,   5,  10,  15,  15,  10,   5, -30},
        {-40, -20,   0,   5,   5,   0, -20, -40},
        {-50, -40, -30, -30, -30, -30, -40, -50},
    },
    { // bishop
        {-20, -10, -10, -10, -10, -10, -10, -20},
        {-10,   0,   0,   0,   0,   0,   0, -10},
        {-10,   0,   5,  10,  10,   5,   0, -10},
        {-10,   5,   5,  10,  10,   5,   5, -10},
        {-10,   0,  10,  10,  10,  10,   0, -10},
        {-10,  10,  10,  10,  10,  10,  10, -10},
        {-10,   5,   0,   0,   0,   0,   5, -10},
        {-20, -10, -10, -10, -10, -10, -10, -20},
    },
    { // rook
        {  0,   0,   0,   0,   0,   0,   0,   0},
        {  5,  10,  10,  10,  10,  10,  10,   5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        {  0,   0,   0,   5,   5,   0,   0,   0},
    },
    { // queen
        {-20, -10, -10,  -5,  -5, -10, -10, -20},
        {-10,   0,   0,   0,   0,   0,   0, -10},
        {-10,   0,   5,   5,   5,   5,   0, -10},
        { -5,   0,   5,   5,   5,   5,   0,  -5},
        { -5,   0,   5,   5,   5,   5,   0,  -5},
        {-10,   0,   5,   5,   5,   5,   0, -10},
        {-10,   0,   0,   0,   0,   0,   0, -10},
        {-20, -10, -10,  -5,  -5, -10, -10, -20},
    },
};

static constexpr int kingMiddlegame[8][8] = {
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-30, -40, -40, -50, -50, -40, -40, -30},
    {-20, -30, -30, -40, -40, -30, -30, -20},
    {-10, -20, -20, -20, -20, -20, -20, -10},
    { 20,  20,   0,   0,   0,   0,  20,  20},
    { 20,  30,  10,   0,   0,  10,  30,  20},
};

static constexpr int kingEndgame[8][8] = {
    {-50, -40, -30, -20, -20, -30, -40, -50},
    {-30, -20, -10,   0,   0, -10, -20, -30},
    {-30, -10,  20,  30,  30,  20, -10, -30},
    {-30, -10,  30,  40,  40,  30, -10, -30},
    {-30, -10,  30,  40,  40,  30, -10, -30},
    {-30, -10,  20,  30,  30,  20, -10, -30},
    {-30, -30,   0,   0,   0,   0, -30, -30},
    {-50, -30, -30, -30, -30, -30, -30, -50},
};

// Few pieces left, and queens only count as an endgame when pawns are scarce
static bool isEndgame(const Board& board) {
    int pieces = 0; // value of everything but pawns, both sides: 6200 at the start
    int queens = 0;
    int pawns = 0;
    for (int r = 0; r < 8; r++) {
        for (int f = 0; f < 8; f++) {
            Piece p = board.pieceAt(r, f);
            if (p == Piece::WHITE_PAWN || p == Piece::BLACK_PAWN) {
                pawns++;
                continue;
            }
            if (p == Piece::WHITE_QUEEN || p == Piece::BLACK_QUEEN) queens++;
            pieces += std::abs(values[static_cast<int>(p)]);
        }
    }
    if (queens > 0 && pawns > 4) return false;
    return pieces <= 2600;
}

int evaluate(const Board& board) {
    const auto& king = isEndgame(board) ? kingEndgame : kingMiddlegame;
    int score = 0;
    for (int r = 0; r < 8; r++) {
        for (int f = 0; f < 8; f++) {
            int piece = static_cast<int>(board.pieceAt(r, f));
            if (piece == 0) continue; // empty square
            bool white = piece <= 6;
            int type = white ? piece : piece - 6; // 1 = pawn ... 6 = king
            const auto& table = type == 6 ? king : tables[type - 1];
            int bonus = table[white ? 7 - r : r][f];
            score += values[piece] + (white ? bonus : -bonus);
        }
    }
    return score;
}
