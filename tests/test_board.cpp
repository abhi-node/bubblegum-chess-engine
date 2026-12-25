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

TEST(Board, BoardPrint) {
    Board b;
    b.print();
}
