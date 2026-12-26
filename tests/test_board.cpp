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
