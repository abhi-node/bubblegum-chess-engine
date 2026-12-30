# Journal

Newest first. Numbers are from `./build-release/bench` (Release, depth 5) on the same Mac.

## 04: One byte per piece (2026-12-29)

| Position | Before | After | Positions searched |
|---|---|---|---|
| busy middlegame | 280 ms | 276 ms | 397,924 |

[Flame graph](04-small-pieces.svg)

- The board went from 296 bytes to 104, but the bot is only about 1.5% faster. The other positions didn't change measurably.
- Old and new were run alternately, and the new one won 10 of 12 times. "Before" is lower than in 03 because timings drift a bit between sessions, so only compare numbers within one entry.
- Lesson: copying the board isn't a big cost any more. Entry 02 already removed most of the copies.

## 03: The board remembers the kings (2026-12-29)

| Position | Before | After | Positions searched |
|---|---|---|---|
| start | 32 ms | 30 ms | 67,444 |
| busy middlegame | 313 ms | 295 ms | 397,924 |
| rook endgame | 9 ms | 8 ms | 16,267 |
| promotions | 11 ms | 10 ms | 17,752 |

[Flame graph](03-kings.svg)

- Same positions and scores as 02. About 6% faster on the busy position.
- `findKing` was 11% of the last graph, but the gain is smaller. Probably because every board copy now carries four more numbers, and `makeMove` has to update them (not measured).
- Still in the way: `isAttacked` is 24%, and creating and freeing move lists is around 15%.

## 02: Pins, and pasting in `pieceAt` (2026-12-29)

| Position | Before | Pins | Pins + `pieceAt` | Positions searched |
|---|---|---|---|---|
| start | 133 ms | 49 ms | 32 ms | 67,444 |
| busy middlegame | 1138 ms | 482 ms | 313 ms | 397,924 |
| rook endgame | 24 ms | 15 ms | 9 ms | 16,267 |
| promotions | 30 ms | 18 ms | 11 ms | 17,752 |

[Flame graph](02-pins.svg)

- Same positions and scores as 01, so this is pure speed.
- Pins: we only copy the board to test king moves, pinned pieces, en passant, or any move when in check.
- `pieceAt` and `sideToMove` moved into `board.h`, so the compiler can paste them in instead of calling them.
- Still in the way: generating moves is 81% of the time.

## 01: Quiescence + better capture ordering (2026-12-29)

| Position | Time | Positions searched |
|---|---|---|
| start | 133 ms | 67,444 |
| busy middlegame | 1138 ms | 397,924 |
| rook endgame | 24 ms | 16,267 |
| promotions | 30 ms | 17,752 |

[Flame graph](01-quiescence.svg) (open it in a browser and click a box to zoom)

- Generating moves takes 91% of the time. `evaluate` takes 4%.
- `inCheck` alone takes 60%, nearly all of it testing whether each move leaves our king in check.
- Quiescence asks for every legal move, then throws away everything that isn't a capture.
