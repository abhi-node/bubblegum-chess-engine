#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "board.h"
#include "rules.h"

// "e2e4" to a Move. Squares off the board are fine: isLegal rejects them
static Move parseMove(const std::string& s) {
    return {s[1] - '1', s[0] - 'a', s[3] - '1', s[2] - 'a'};
}

static std::string moveToString(const Move& m) {
    std::string s;
    s += static_cast<char>('a' + m.fromFile);
    s += static_cast<char>('1' + m.fromRank);
    s += static_cast<char>('a' + m.toFile);
    s += static_cast<char>('1' + m.toRank);
    return s;
}

static Move randomMove(const std::vector<Move>& moves, std::mt19937& rng) {
    std::uniform_int_distribution<std::size_t> pick(0, moves.size() - 1);
    return moves[pick(rng)];
}

int main() {
    std::mt19937 rng(std::random_device{}()); // a different game each run
    Board board;

    while (true) {
        std::vector<Move> moves = generateMoves(board);
        if (moves.empty()) {
            std::cout << "no moves left\n";
            break;
        }

        Move m;
        if (board.sideToMove()) {
            board.print();
            std::cout << "your move: ";
            std::string input;
            if (!(std::cin >> input) || input == "quit") break;
            if (input.size() != 4 || !isLegal(board, parseMove(input))) {
                std::cout << "not legal, try again\n";
                continue;
            }
            m = parseMove(input);
        } else {
            m = randomMove(moves, rng);
            std::cout << "bot plays " << moveToString(m) << "\n";
        }

        Piece taken = board.pieceAt(m.toRank, m.toFile);
        board.makeMove(m);

        // No checkmate yet, so the game ends when a king is taken
        if (taken == Piece::WHITE_KING || taken == Piece::BLACK_KING) {
            board.print();
            std::cout << (taken == Piece::BLACK_KING ? "you win!\n" : "bot wins, somehow\n");
            break;
        }
    }
}
