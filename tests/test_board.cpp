#include "board.h"

#include <bit>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

// Examples of how GoogleTest works. Replace them with real board tests.

// TEST(group, name). EXPECT_EQ prints both values if they differ.
TEST(Examples, CompareValues) {
    EXPECT_EQ(std::popcount(0b1011u), 3);
}

// ASSERT stops this test on failure; EXPECT records it and keeps going.
// Use ASSERT when the next lines would be unsafe, like indexing below.
TEST(Examples, StopEarly) {
    std::vector<std::string> fields = {"w", "KQkq"};
    ASSERT_EQ(fields.size(), 2u);
    EXPECT_EQ(fields[0], "w");
}

// Passes only if the call throws this type of exception.
TEST(Examples, BadInputThrows) {
    EXPECT_THROW(std::stoi("abc"), std::invalid_argument);
}

TEST(Board, StartFenMatchesDefaultBoard) {
    Board a;
    Board b("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    for (int r = 0; r < 8; r++) {
        for (int f = 0; f < 8; f++) {
            EXPECT_EQ(a.pieceAt(r, f), b.pieceAt(r, f)) << "rank " << r << ", file " << f;
        }
    }
}

TEST(Fen, LoadsPositionAfterE4) {
    Board b("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1");
    EXPECT_EQ(b.pieceAt(3, 4), Piece::WHITE_PAWN); // e4
    EXPECT_EQ(b.pieceAt(1, 4), Piece::EMPTY);      // e2
    EXPECT_FALSE(b.sideToMove());                  // false = black
}

TEST(Fen, NinePawnsOnARankThrows) {
    EXPECT_THROW(Board("rnbqkbnr/ppppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"),
                 std::invalid_argument);
}

TEST(MakeMove, MovesPieceAndPassesTurn) {
    Board b;
    b.makeMove({1, 4, 3, 4}); // e2 to e4
    EXPECT_EQ(b.pieceAt(3, 4), Piece::WHITE_PAWN);
    EXPECT_EQ(b.pieceAt(1, 4), Piece::EMPTY);
    EXPECT_FALSE(b.sideToMove()); // false = black
}

TEST(MakeMove, CaptureReplacesPiece) {
    Board b;
    b.makeMove({0, 0, 7, 0}); // a1 takes a8, not legal but makeMove doesn't check
    EXPECT_EQ(b.pieceAt(7, 0), Piece::WHITE_ROOK);
    EXPECT_EQ(b.pieceAt(0, 0), Piece::EMPTY);
}

TEST(Fen, BadCastlingLetterThrows) {
    EXPECT_THROW(Board("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KXkq - 0 1"),
                 std::invalid_argument);
}

static void expectKings(const Board& b, int whiteRank, int whiteFile, int blackRank, int blackFile) {
    EXPECT_EQ(b.kingRank(true), whiteRank);
    EXPECT_EQ(b.kingFile(true), whiteFile);
    EXPECT_EQ(b.kingRank(false), blackRank);
    EXPECT_EQ(b.kingFile(false), blackFile);
}

TEST(Board, KnowsWhereTheKingsAre) {
    expectKings(Board(), 0, 4, 7, 4);
    expectKings(Board("8/8/8/8/8/8/8/8 w - - 0 1"), -1, -1, -1, -1);

    Board moved("8/2k5/8/8/8/5K2/8/8 w - - 0 1");
    expectKings(moved, 2, 5, 6, 2);
    moved.makeMove({2, 5, 3, 5}); // f3f4
    moved.makeMove({6, 2, 5, 3}); // c7d6
    expectKings(moved, 3, 5, 5, 3);

    Board castled("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    castled.makeMove({0, 4, 0, 6}); // white kingside
    castled.makeMove({7, 4, 7, 2}); // black queenside
    expectKings(castled, 0, 6, 7, 2);
}

TEST(Hash, MoveOrderDoesNotMatter) {
    Board a;
    a.makeMove({0, 6, 2, 5}); // g1f3
    a.makeMove({7, 6, 5, 5}); // g8f6
    a.makeMove({0, 1, 2, 2}); // b1c3
    Board b;
    b.makeMove({0, 1, 2, 2});
    b.makeMove({7, 6, 5, 5});
    b.makeMove({0, 6, 2, 5});
    EXPECT_EQ(a.hash(), b.hash());
}

TEST(Hash, GoingBackReturnsTheOldHash) {
    Board b;
    b.makeMove({0, 6, 2, 5}); // g1f3
    b.makeMove({7, 6, 5, 5}); // g8f6
    EXPECT_NE(b.hash(), Board().hash());
    b.makeMove({2, 5, 0, 6}); // f3g1
    b.makeMove({5, 5, 7, 6}); // f6g8
    EXPECT_EQ(b.hash(), Board().hash());
}

TEST(Hash, SamePiecesDifferentPosition) {
    Board base("r3k2r/8/8/8/3pP3/8/8/R3K2R b KQkq - 0 1");
    Board whiteToMove("r3k2r/8/8/8/3pP3/8/8/R3K2R w KQkq - 0 1");
    Board lessCastling("r3k2r/8/8/8/3pP3/8/8/R3K2R b KQk - 0 1");
    Board enPassant("r3k2r/8/8/8/3pP3/8/8/R3K2R b KQkq e3 0 1");
    EXPECT_NE(base.hash(), whiteToMove.hash());
    EXPECT_NE(base.hash(), lessCastling.hash());
    EXPECT_NE(base.hash(), enPassant.hash());
}

// No black pawn next to e4, so nobody can use the e3 square
TEST(Hash, UselessEnPassantSquareChangesNothing) {
    Board marked("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1");
    Board unmarked("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");
    EXPECT_EQ(marked.hash(), unmarked.hash());
}

TEST(MakeMove, CountsPliesSinceACaptureOrPawnMove) {
    Board b("4k3/8/8/3p4/8/4N3/P7/4K3 w - - 7 20");
    b.makeMove({0, 4, 0, 3}); // king move
    EXPECT_EQ(b.halfmoves(), 8);
    b.makeMove({7, 4, 7, 3});
    EXPECT_EQ(b.halfmoves(), 9);
    b.makeMove({2, 4, 4, 3}); // knight takes d5
    EXPECT_EQ(b.halfmoves(), 0);
    b.makeMove({7, 3, 7, 2});
    EXPECT_EQ(b.halfmoves(), 1);
    b.makeMove({1, 0, 2, 0}); // pawn move
    EXPECT_EQ(b.halfmoves(), 0);
}
