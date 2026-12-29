#include "search.h"

#include <gtest/gtest.h>

TEST(Evaluate, CountsPieces) {
    EXPECT_EQ(evaluate(Board()), 0);
    Board noBlackQueen("rnb1kbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    EXPECT_EQ(evaluate(noBlackQueen), 900);
}

TEST(Search, FindsMateInOne) {
    std::mt19937 rng(1);
    Board b("6k1/5ppp/8/8/8/8/8/R3K3 w - - 0 1");
    EXPECT_EQ(bestMove(b, 3, rng), (Move{0, 0, 7, 0})); // a1a8
}

TEST(Search, StalemateIsADraw) {
    Board b("7k/5K2/6Q1/8/8/8/8/8 b - - 0 1");
    EXPECT_EQ(minimax(b, 1), 0);
}

// The d4 pawn is protected by e3, so taking it loses the queen
TEST(Search, DepthTwoSeesTheRecapture) {
    std::mt19937 rng(1);
    Board b("3q3k/8/8/8/3P4/4P3/8/7K b - - 0 1");
    Move grab{7, 3, 3, 3}; // d8 takes d4
    EXPECT_EQ(bestMove(b, 1, rng), grab);
    EXPECT_NE(bestMove(b, 2, rng), grab);
}

static const char* const positions[] = {
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
    "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
    "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
    "n1n5/PPPk4/8/8/8/8/4Kppp/5N1N b - - 0 1",
};

TEST(AlphaBeta, SameScoreAsMinimax) {
    for (const char* fen : positions) {
        Board b(fen);
        for (int depth = 1; depth <= 3; depth++) {
            EXPECT_EQ(alphaBeta(b, depth, -INF, INF), minimax(b, depth)) << fen << " depth " << depth;
        }
    }
}

// A pruned move's score is only a bound, so it must never count as a tie
TEST(AlphaBeta, BestMoveIsReallyBest) {
    for (const char* fen : positions) {
        Board b(fen);
        int best = minimax(b, 2);
        for (unsigned seed = 0; seed < 20; seed++) {
            std::mt19937 rng(seed);
            Board next = b;
            next.makeMove(bestMove(b, 2, rng));
            EXPECT_EQ(minimax(next, 1), best) << fen << " seed " << seed;
        }
    }
}
