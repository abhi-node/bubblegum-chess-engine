# Journal

Newest first. Numbers are from `./build-release/bench` (Release, depth 5) on the same Mac.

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
