# N-Queens

[![CI](https://github.com/gadatiaamaan/N-Queens/actions/workflows/ci.yml/badge.svg)](https://github.com/gadatiaamaan/N-Queens/actions/workflows/ci.yml)

Places N queens on an N×N chessboard so that none of them attack each other. Written in C++17 with no dependencies.

**The short version:** the [Overview](docs/OVERVIEW.md) covers what it does and how it's built, in two minutes.

```
> 8
Q . . . . . . .
. . . . Q . . .
. . . . . . . Q
. . . . . Q . .
. . Q . . . . .
. . . . . . Q .
. Q . . . . . .
. . . Q . . . .
Found by backtracking, after placing a queen 113 times.
Checked: no queens attack each other.

> count 8
Solutions: 92
```

## Run it

You need `make` and a C++17 compiler.

```sh
make run        # build and start the program
make test       # run the tests
make sanitize   # run the tests with memory and undefined behavior checks
make leakcheck  # run the tests under Valgrind (Linux)
```

| Enter | Result |
| --- | --- |
| `8` | One solution, for boards up to 1,000,000 |
| `all 6` | Every solution, for boards up to 8 |
| `count 10` | The number of solutions, for boards up to 15 |

Boards over 40 are solved and checked, but not drawn.

## How it works

There are three methods, each suited to a different question:

- **Backtracking** finds solutions one at a time. It places a queen in each row, and when a row has no safe square, it goes back and moves the previous queen. The queens are kept on a stack. The program uses this for boards up to 20.
- **A known pattern** solves larger boards without searching. It places queens a knight's move apart, with small changes for some sizes.
- **Bitmasks** count solutions. Each row is a single number where every bit is a column, so all the safe squares are found at once.

Checking whether a square is safe takes three lookups, however large the board is. Squares on the same diagonal share the same row plus column, or the same row minus column, so the solver only has to remember which of those are taken.

## Files

| File | Contents |
| --- | --- |
| `Solver.h`, `Solver.cpp` | The three methods, and a function that checks a solution |
| `main.cpp` | The program |
| `tests/test_solver.cpp` | The tests |
