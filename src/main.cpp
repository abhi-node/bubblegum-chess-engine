#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include "board.h"
#include "rules.h"
#include "search.h"

// "e2e4" or "e7e8=Q". Returns nothing if the text isn't shaped like a move.
// Squares off the board are fine: isLegal rejects them
static std::optional<Move> parseMove(const std::string& s) {
    if (s.size() != 4 && s.size() != 6) return std::nullopt;
    Move m{s[1] - '1', s[0] - 'a', s[3] - '1', s[2] - 'a'};
    if (s.size() == 6) {
        if (s[4] != '=') return std::nullopt;
        switch (s[5]) { // you always play white
            case 'Q': m.promotion = Piece::WHITE_QUEEN; break;
            case 'R': m.promotion = Piece::WHITE_ROOK; break;
            case 'B': m.promotion = Piece::WHITE_BISHOP; break;
            case 'N': m.promotion = Piece::WHITE_KNIGHT; break;
            default: return std::nullopt;
        }
    }
    return m;
}

static std::string moveToString(const Move& m) {
    std::string s;
    s += static_cast<char>('a' + m.fromFile);
    s += static_cast<char>('1' + m.fromRank);
    s += static_cast<char>('a' + m.toFile);
    s += static_cast<char>('1' + m.toRank);
    if (m.promotion != Piece::EMPTY) {
        s += '=';
        s += charFromPiece(m.promotion);
    }
    return s;
}

static constexpr int botDepth = 5; // how many half-moves the bot looks ahead

int main() {
    std::mt19937 rng(std::random_device{}()); // a different game each run
    Board board;
    History history{board.hash()};

    while (true) {
        std::vector<Move> moves = generateMoves(board);
        if (moves.empty()) {
            board.print();
            bool white = board.sideToMove();
            if (!inCheck(board, white)) std::cout << "stalemate, it's a draw\n";
            else std::cout << (white ? "checkmate, bot wins!\n" : "checkmate, you win!\n");
            break;
        }
        if (isDraw(board, history)) {
            board.print();
            std::cout << (board.halfmoves() >= 100 ? "50-move rule" : "third repetition") << ", it's a draw\n";
            break;
        }

        Move m;
        if (board.sideToMove()) {
            board.print();
            std::cout << "your move: ";
            std::string input;
            if (!(std::cin >> input) || input == "quit") break;
            std::optional<Move> parsed = parseMove(input);
            // "e7e8" on its own means promote to a queen
            if (parsed && parsed->promotion == Piece::EMPTY && !isLegal(board, *parsed))
                parsed->promotion = Piece::WHITE_QUEEN;
            if (!parsed || !isLegal(board, *parsed)) {
                std::cout << "not legal, try again\n";
                continue;
            }
            m = *parsed;
        } else {
            m = bestMove(board, botDepth, rng, history);
            std::cout << "bot plays " << moveToString(m) << "\n";
        }

        board.makeMove(m);
        history.push_back(board.hash());
    }
}
