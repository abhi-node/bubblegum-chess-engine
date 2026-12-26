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
