# BubbleGum - the sequel to the GUM chess engine, written in C++ with bitboards, zobrist hashing and NNUE

## Build and run

Needs CMake 3.25+ and a C++20 compiler. The first setup downloads GoogleTest.

```
cmake -B build            # set up, once
cmake --build build       # compile, after every change
./build/bubblegum         # run
```

The build above is Debug: it catches bugs, but the bot thinks slowly. To play, use a Release build:

```
cmake -B build-release -DCMAKE_BUILD_TYPE=Release   # once
cmake --build build-release && ./build-release/bubblegum
```

## Test

```
ctest --test-dir build --output-on-failure
```
