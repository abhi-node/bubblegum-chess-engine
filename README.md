# BubbleGum - the sequel to the GUM chess engine, written in C++ with bitboards, zobrist hashing and NNUE

## Build and run

Needs CMake 3.25+ and a C++20 compiler. The first setup downloads GoogleTest.

```
cmake -B build            # set up, once
cmake --build build       # compile, after every change
./build/bubblegum         # run
```

## Test

```
ctest --test-dir build --output-on-failure
```
