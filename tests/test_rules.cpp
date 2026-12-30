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

TEST(EnPassant, CaptureRemovesThePawn) {
    Board b("8/8/8/3Pp3/8/8/8/8 w - e6 0 1");
    ASSERT_TRUE(isLegal(b, {4, 3, 5, 4})); // d5 takes e6
    b.makeMove({4, 3, 5, 4});
    EXPECT_EQ(b.pieceAt(5, 4), Piece::WHITE_PAWN);
    EXPECT_EQ(b.pieceAt(4, 4), Piece::EMPTY); // black's pawn was on e5
}

TEST(EnPassant, OnlyLastsOneTurn) {
    Board b("4k3/3p4/8/4P3/8/8/8/4K3 b - - 0 1");
    b.makeMove({6, 3, 4, 3}); // d7 to d5
    EXPECT_TRUE(isLegal(b, {4, 4, 5, 3}));
    b.makeMove({0, 4, 1, 4}); // both kings move instead
    b.makeMove({7, 4, 6, 4});
    EXPECT_FALSE(isLegal(b, {4, 4, 5, 3}));
}

// Taking removes both pawns from the row, so the h5 rook would hit the king
TEST(EnPassant, CannotExposeOwnKing) {
    Board b("8/8/8/K2Pp2r/8/8/8/4k3 w - e6 0 1");
    EXPECT_FALSE(isLegal(b, {4, 3, 5, 4}));
}

TEST(Perft, EndgameWithEnPassant) {
    Board b("8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1");
    EXPECT_EQ(perft(b, 1), 14u);
    EXPECT_EQ(perft(b, 2), 191u);
    EXPECT_EQ(perft(b, 3), 2812u);
    EXPECT_EQ(perft(b, 4), 43238u);
}

TEST(Promotion, OffersFourPieces) {
    Board b("8/4P3/8/8/8/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 4u);
    EXPECT_FALSE(isLegal(b, {6, 4, 7, 4})); // staying a pawn isn't an option
}

TEST(Promotion, CapturingPromotesToo) {
    Board b("3r4/4P3/8/8/8/8/8/8 w - - 0 1");
    EXPECT_EQ(generateMoves(b).size(), 8u); // 4 on e8, 4 taking d8
}

TEST(Promotion, ReplacesThePawn) {
    Board b("8/4P3/8/8/8/8/8/8 w - - 0 1");
    b.makeMove({6, 4, 7, 4, Piece::WHITE_KNIGHT});
    EXPECT_EQ(b.pieceAt(7, 4), Piece::WHITE_KNIGHT);
    EXPECT_EQ(b.pieceAt(6, 4), Piece::EMPTY);
}

TEST(Perft, Promotions) {
    Board b("n1n5/PPPk4/8/8/8/8/4Kppp/5N1N b - - 0 1");
    EXPECT_EQ(perft(b, 1), 24u);
    EXPECT_EQ(perft(b, 2), 496u);
    EXPECT_EQ(perft(b, 3), 9483u);
    EXPECT_EQ(perft(b, 4), 182838u);
}

TEST(Castling, MovesTheRookToo) {
    Board b("4k3/8/8/8/8/8/8/R3K2R w KQ - 0 1");
    EXPECT_TRUE(isLegal(b, {0, 4, 0, 2})); // e1c1
    ASSERT_TRUE(isLegal(b, {0, 4, 0, 6})); // e1g1
    b.makeMove({0, 4, 0, 6});
    EXPECT_EQ(b.pieceAt(0, 6), Piece::WHITE_KING);
    EXPECT_EQ(b.pieceAt(0, 5), Piece::WHITE_ROOK);
    EXPECT_EQ(b.pieceAt(0, 7), Piece::EMPTY);
}

TEST(Castling, CannotCrossAttackedSquare) {
    Board b("4kr2/8/8/8/8/8/8/R3K2R w KQ - 0 1");
    EXPECT_FALSE(isLegal(b, {0, 4, 0, 6})); // the f8 rook attacks f1
    EXPECT_TRUE(isLegal(b, {0, 4, 0, 2}));
}

TEST(Castling, CapturedRookLosesTheRight) {
    Board b("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    b.makeMove({0, 0, 7, 0}); // a1 takes a8
    EXPECT_FALSE(b.canCastle(true, false));
    EXPECT_FALSE(b.canCastle(false, false));
    EXPECT_TRUE(b.canCastle(true, true));
    EXPECT_TRUE(b.canCastle(false, true));
}

// Known as Kiwipete, famous for catching castling bugs
TEST(Perft, Kiwipete) {
    Board b("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    EXPECT_EQ(perft(b, 1), 48u);
    EXPECT_EQ(perft(b, 2), 2039u);
    EXPECT_EQ(perft(b, 3), 97862u);
}

// Counts wrong hashes instead of checking each one, so a bug doesn't print thousands of lines
static int wrongHashes(const Board& b, int depth) {
    if (depth == 0) return 0;
    int wrong = 0;
    for (const Move& m : generateMoves(b)) {
        Board next = b;
        next.makeMove(m);
        if (next.hash() != next.hashFromScratch()) wrong++;
        wrong += wrongHashes(next, depth - 1);
    }
    return wrong;
}

TEST(Hash, UpdatedHashMatchesFromScratch) {
    const char* fens[] = {
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
        "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
        "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
        "n1n5/PPPk4/8/8/8/8/4Kppp/5N1N b - - 0 1",
    };
    for (const char* fen : fens) EXPECT_EQ(wrongHashes(Board(fen), 3), 0) << fen;
}

static void play(Board& b, History& history, const Move& m) {
    b.makeMove(m);
    history.push_back(b.hash());
}

TEST(Draw, ThirdRepetition) {
    Board b;
    History history{b.hash()};
    for (int round = 0; round < 2; round++) {
        EXPECT_FALSE(isDraw(b, history)) << "seen " << round + 1 << " times";
        play(b, history, {0, 6, 2, 5}); // knights out and back
        play(b, history, {7, 6, 5, 5});
        play(b, history, {2, 5, 0, 6});
        play(b, history, {5, 5, 7, 6});
    }
    EXPECT_TRUE(isDraw(b, history)); // start position for the third time
}

TEST(Draw, FiftyMoveRule) {
    EXPECT_FALSE(isDraw(Board("4k3/8/8/8/8/8/8/R3K3 w - - 99 80"), {}));
    EXPECT_TRUE(isDraw(Board("4k3/8/8/8/8/8/8/R3K3 w - - 100 80"), {}));
}

TEST(Draw, CheckmateBeatsTheFiftyMoveRule) {
    Board mated("R5k1/5ppp/8/8/8/8/8/4K3 b - - 100 80");
    EXPECT_TRUE(generateMoves(mated).empty());
    EXPECT_FALSE(isDraw(mated, {}));
}
