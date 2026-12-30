#include "search.h"

#include <gtest/gtest.h>

#include "evaluate.h"

TEST(Evaluate, CountsPieces) {
    EXPECT_EQ(evaluate(Board()), 0);
    Board noBlackQueen("rnb1kbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    EXPECT_EQ(evaluate(noBlackQueen), 895); // a queen on d8 is worth 900 - 5
}

TEST(Evaluate, MirroredPositionIsOpposite) {
    Board b("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    Board mirrored("r3k2r/pppbbppp/2n2q1P/1P2p3/3pn3/BN2PNP1/P1PPQPB1/R3K2R b KQkq - 0 1");
    EXPECT_NE(evaluate(b), 0);
    EXPECT_EQ(evaluate(b), -evaluate(mirrored));
}

TEST(Evaluate, DevelopingAKnightIsGood) {
    Board b;
    b.makeMove({0, 6, 2, 5}); // g1f3
    EXPECT_EQ(evaluate(b), 50);
}

TEST(Evaluate, KingHidesInTheMiddlegame) {
    Board onG1("3qk3/pppp4/8/8/8/8/PPPP4/3Q2K1 w - - 0 1");
    Board onE4("3qk3/pppp4/8/8/4K3/8/PPPP4/3Q4 w - - 0 1");
    EXPECT_GT(evaluate(onG1), evaluate(onE4));
}

TEST(Evaluate, KingWalksOutInTheEndgame) {
    Board onG1("4k3/pppp4/8/8/8/8/PPPP4/6K1 w - - 0 1");
    Board onE4("4k3/pppp4/8/8/4K3/8/PPPP4/8 w - - 0 1");
    EXPECT_GT(evaluate(onE4), evaluate(onG1));

    // Queens are still on, but there are few pawns
    Board queensG1("3qk3/pp6/8/8/8/8/PP6/3Q2K1 w - - 0 1");
    Board queensE4("3qk3/pp6/8/8/4K3/8/PP6/3Q4 w - - 0 1");
    EXPECT_GT(evaluate(queensE4), evaluate(queensG1));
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
TEST(Search, DepthOneSeesTheRecapture) {
    std::mt19937 rng(1);
    Board b("3q3k/8/8/8/3P4/4P3/8/7K b - - 0 1");
    Move grab{7, 3, 3, 3}; // d8 takes d4
    EXPECT_NE(bestMove(b, 1, rng), grab);
}

// Black's pawn can take the knight, so white isn't really ahead
TEST(Quiesce, SeesAHangingPiece) {
    Board b("4k3/8/8/2p5/3N4/8/8/4K3 b - - 0 1");
    EXPECT_GT(evaluate(b), 0);
    EXPECT_LT(quiesce(b, -INF, INF), 0);
}

// The only capture loses the queen, so black stops instead
TEST(Quiesce, CanRefuseABadCapture) {
    Board b("3q3k/8/8/8/3P4/4P3/8/7K b - - 0 1");
    EXPECT_EQ(quiesce(b, -INF, INF), evaluate(b));
}

// The knight checks the king and attacks the rook, and white can't just stop there
TEST(Quiesce, CannotStandPatInCheck) {
    Board b("4k3/8/8/8/8/8/2n5/R3K3 w - - 0 1");
    EXPECT_GT(evaluate(b), 0);
    EXPECT_LT(quiesce(b, -INF, INF), 0);
}

// Fairly calm ones: minimax has to follow every capture, which explodes in a busy middlegame
static const char* const positions[] = {
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
    "r1bqk1nr/pppp1ppp/2n5/2b1p3/2B1P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 0 1",
    "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
    "n1n5/PPPk4/8/8/8/8/4Kppp/5N1N b - - 0 1",
};

TEST(AlphaBeta, SameScoreAsMinimax) {
    for (const char* fen : positions) {
        Board b(fen);
        for (int depth = 1; depth <= 2; depth++) {
            History history{b.hash()};
            EXPECT_EQ(alphaBeta(b, depth, -INF, INF, history), minimax(b, depth)) << fen << " depth " << depth;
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

// The kings shuffle until white playing g1h1 would be the third repetition
static const Move repeat{0, 6, 0, 7}; // g1h1
static Board shuffleKings(const char* fen, History& history) {
    Board b(fen); // white king on h1, black to move
    history.push_back(b.hash());
    const Move shuffle[] = {{7, 6, 7, 7}, {0, 7, 0, 6}, {7, 7, 7, 6}, repeat,
                            {7, 6, 7, 7}, {0, 7, 0, 6}, {7, 7, 7, 6}};
    for (const Move& m : shuffle) {
        b.makeMove(m);
        history.push_back(b.hash());
    }
    return b;
}

TEST(SearchDraw, RepetitionScoresZeroEvenWhenWinning) {
    History history;
    Board b = shuffleKings("6k1/8/8/8/Q7/8/8/7K b - - 0 1", history);
    EXPECT_GT(alphaBeta(b, 2, -INF, INF, history), 500);
    b.makeMove(repeat);
    history.push_back(b.hash());
    EXPECT_EQ(alphaBeta(b, 2, -INF, INF, history), 0);
}

TEST(SearchDraw, AvoidsRepetitionWhenWinning) {
    std::mt19937 rng(1);
    History history;
    Board b = shuffleKings("6k1/8/8/8/Q7/8/8/7K b - - 0 1", history);
    EXPECT_NE(bestMove(b, 2, rng, history), repeat);
}

TEST(SearchDraw, TakesRepetitionWhenLosing) {
    std::mt19937 rng(1);
    History history;
    Board b = shuffleKings("6k1/8/8/q7/8/8/8/7K b - - 0 1", history);
    EXPECT_EQ(bestMove(b, 2, rng, history), repeat);
}
