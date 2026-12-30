// Searches the same positions every time, so speed can be compared between versions
#include <chrono>
#include <cstdlib>
#include <iostream>

#include "search.h"

static constexpr int benchDepth = 5;

struct Position {
    const char* name;
    const char* fen;
};

static constexpr Position positions[] = {
    {"start", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"},
    {"busy middlegame", "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"},
    {"rook endgame", "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1"},
    {"promotions", "n1n5/PPPk4/8/8/8/8/4Kppp/5N1N b - - 0 1"},
};

// "bench 10" repeats everything 10 times, which gives a profiler more to look at
int main(int argc, char** argv) {
    int rounds = argc > 1 ? std::atoi(argv[1]) : 1;
    for (int i = 0; i < rounds; i++) {
        for (const Position& p : positions) {
            Board board(p.fen);
            History history{board.hash()};
            nodesSearched = 0;
            auto start = std::chrono::steady_clock::now();
            int score = alphaBeta(board, benchDepth, -INF, INF, history);
            std::chrono::duration<double, std::milli> ms = std::chrono::steady_clock::now() - start;
            std::cout << p.name << ": " << static_cast<int>(ms.count()) << " ms, "
                      << nodesSearched << " positions, score " << score << "\n";
        }
    }
}
