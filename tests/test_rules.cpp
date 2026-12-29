#include "rules.h"

#include <gtest/gtest.h>

TEST(Knight, HasEightMovesInTheMiddle) {
    Board b("8/8/8/8/4N3/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 8u);
}

TEST(Knight, HasTwoMovesInTheCorner) {
    Board b("8/8/8/8/8/8/8/N7 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 2u);
}

TEST(Knight, TakesEnemyButNotOwnPiece) {
    Board b("8/8/8/8/8/1P6/2p5/N7 w - - 0 1");
    EXPECT_TRUE(isLegal(b, {0, 0, 1, 2}));  // a1 takes c2, black pawn
    EXPECT_FALSE(isLegal(b, {0, 0, 2, 1})); // b3 has our own pawn
}

TEST(Knight, CannotMoveOnOpponentsTurn) {
    Board b("8/8/8/4n3/8/8/8/8 w - - 0 1");
    EXPECT_TRUE(generateMoves(b).empty());
}

TEST(Sliding, RookOnOpenBoard) {
    Board b("8/8/8/8/4R3/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 14u);
}

TEST(Sliding, BishopOnOpenBoard) {
    Board b("8/8/8/8/4B3/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 13u);
}

TEST(Sliding, QueenOnOpenBoard) {
    Board b("8/8/8/8/4Q3/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 27u); // rook + bishop
}

TEST(Sliding, StopsAtPieces) {
    Board b("8/8/8/8/8/P7/8/R1p5 w - - 0 1");
    EXPECT_TRUE(isLegal(b, {0, 0, 1, 0}));  // a2 is empty
    EXPECT_FALSE(isLegal(b, {0, 0, 2, 0})); // a3 has our own pawn
    EXPECT_FALSE(isLegal(b, {0, 0, 3, 0})); // a4 is behind it
    EXPECT_TRUE(isLegal(b, {0, 0, 0, 2}));  // takes c1, black pawn
    EXPECT_FALSE(isLegal(b, {0, 0, 0, 3})); // d1 is behind it
}

TEST(Pawn, StartPositionHasTwentyMoves) {
    Board white("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    Board black("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1");
    EXPECT_EQ(generateMoves(white).size(), 20u); // 16 pawn + 4 knight
    EXPECT_EQ(generateMoves(black).size(), 20u);
}

TEST(Pawn, CannotJumpOverPiece) {
    Board b("8/8/8/8/8/4p3/4P3/8 w - - 0 1");
    EXPECT_TRUE(generateMoves(b).empty());
}

TEST(Pawn, DoublePushBlocked) {
    Board b("8/8/8/8/4p3/8/4P3/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 1u);
    EXPECT_TRUE(isLegal(b, {1, 4, 2, 4})); // e3 only
}

TEST(Pawn, CapturesDiagonallyNotForward) {
    Board b("8/8/8/3ppp2/4P3/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 2u);
    EXPECT_TRUE(isLegal(b, {3, 4, 4, 3})); // takes d5
    EXPECT_TRUE(isLegal(b, {3, 4, 4, 5})); // takes f5
}

TEST(King, HasEightMovesInTheMiddle) {
    Board b("8/8/8/8/4K3/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 8u);
}

TEST(King, HasThreeMovesInTheCorner) {
    Board b("8/8/8/8/8/8/8/K7 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 3u);
}

TEST(King, TakesEnemyButNotOwnPiece) {
    Board b("8/8/8/8/8/8/Pp6/K7 w - - 0 1");
    EXPECT_TRUE(isLegal(b, {0, 0, 1, 1}));  // a1 takes b2, black pawn
    EXPECT_FALSE(isLegal(b, {0, 0, 1, 0})); // a2 has our own pawn
}

TEST(King, BlackKingMovesOnBlacksTurn) {
    Board b("8/8/8/4k3/8/8/8/8 b - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 8u);
}

TEST(Check, PinnedKnightCannotMove) {
    Board b("4r3/8/8/8/4N3/8/8/4K3 w - - 0 1");
    EXPECT_FALSE(isLegal(b, {3, 4, 5, 5})); // e4 to f6 would open the e-file
}

TEST(Check, KingAvoidsPawnAttacks) {
    Board b("8/8/8/8/8/3p4/8/4K3 w - - 0 1");
    EXPECT_FALSE(isLegal(b, {0, 4, 1, 4})); // e2 is attacked by the d3 pawn
    EXPECT_TRUE(isLegal(b, {0, 4, 1, 3}));  // d2 isn't, pawns don't attack forward
}

TEST(Check, FoolsMateIsCheckmate) {
    Board b("rnb1kbnr/pppp1ppp/8/4p3/6Pq/5P2/PPPPP2P/RNBQKBNR w KQkq - 1 3");
    EXPECT_TRUE(generateMoves(b).empty());
    EXPECT_TRUE(inCheck(b, true));
}

TEST(Check, StalemateIsNotCheck) {
    Board b("7k/5K2/6Q1/8/8/8/8/8 b - - 0 1");
    EXPECT_TRUE(generateMoves(b).empty());
    EXPECT_FALSE(inCheck(b, false));
}

// Counts every position reachable in exactly `depth` half-moves
static std::size_t perft(const Board& board, int depth) {
    if (depth == 0) return 1;
    std::size_t count = 0;
    for (const Move& m : generateMoves(board)) {
        Board next = board;
        next.makeMove(m);
        count += perft(next, depth - 1);
    }
    return count;
}

TEST(Perft, StartPosition) {
    Board b;
    EXPECT_EQ(perft(b, 1), 20u);
    EXPECT_EQ(perft(b, 2), 400u);
    EXPECT_EQ(perft(b, 3), 8902u);
    EXPECT_EQ(perft(b, 4), 197281u);
}
