# N-Queens at a Glance

**A solver for a classic chess puzzle: place N queens on an N×N board so that none of them attack each other. Written in C++17, with every answer checked.**

---

## In plain terms

A queen attacks along its row, its column, and both diagonals. Placing 8 of them on a chessboard so that none attack each other is harder than it sounds: there are over 4 billion ways to choose the squares, and only 92 of them work.

The program can:

- **Solve a board** of any size up to a million, and draw it if it fits on the screen.
- **Show every solution** for smaller boards.
- **Count the solutions** for boards up to 15×15, which has 2,279,184.

## For engineers

Three approaches to the same problem in **C++17**, each chosen for what it does best.

- **Backtracking with an explicit stack:** finds solutions one at a time, so the caller can stop after any of them.
- **Constant-time checks:** columns and diagonals are tracked separately, so testing a square takes three lookups.
- **A direct construction:** solves a board of a million queens without searching.
- **Bitmask counting:** finds every safe square in a row with a few bit operations.
- **Verified:** solution counts match the published numbers for boards up to 12.

---

## A two-minute tour

Start it with `make run`, then try these in order:

| Enter | What it shows |
|---|---|
| `8` | The classic puzzle, and how many times a queen was placed to solve it |
| `3` | A board with no solution |
| `all 4` | Both solutions for a 4×4 board, which mirror each other |
| `20` | How quickly the search grows: 199,635 placements |
| `1000000` | A million queens, placed with a pattern and then checked |
| `count 12` | All 14,200 solutions for a 12×12 board, counted |

---

## Questions and answers

**What is backtracking?**
Building an answer one step at a time, and undoing the last step when it leads nowhere. Whole groups of bad boards are skipped without looking at them. The same idea is used to solve sudoku and to plan schedules.

**Why three methods?**
They answer different questions. Backtracking can list solutions, but takes too long to find one on many large boards. The pattern gives one solution right away, but can't list the others. Bitmasks are good for counting every solution.

**Why rebuild it?**
The first version gave wrong answers. It only checked whether a queen was diagonally next to the one in the row before, and missed queens further away. On an 8×8 board, three pairs of queens attacked each other. Small boards of 4 and 5 happened to come out right, which hid the bug.

**How do I know it's right now?**
The program checks every solution before showing the result. The tests also compare that check with a simpler one for all 46,656 ways to place 6 queens in 6 rows, and confirm that the solver finds exactly as many solutions as have been published.

**What are its limits?**
Counting stops at 15×15, because each larger size takes several times longer. For boards over 20, it shows only the solution from the pattern.

---

## Key facts

| | |
|---|---|
| **Stack** | C++17 and Make, with no other dependencies |
| **Methods** | Backtracking, direct construction, and bitmasks |
| **Largest board** | 1,000,000 × 1,000,000 |
| **Tests** | 12 checks, including every board size from 4 to 3,000: `make test` |
| **Setup** | One command: `make run` |

## Links

- **Source code:** [github.com/gadatiaamaan/N-Queens](https://github.com/gadatiaamaan/N-Queens)
- **Run it, and see how it works:** [README.md](../README.md)
