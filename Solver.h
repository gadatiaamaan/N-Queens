#ifndef SOLVER_H
#define SOLVER_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

// The column of the queen in each row, counting from 0. There is always
// exactly one queen in a row.
using Board = std::vector<std::size_t>;

// Whether no two queens share a column or a diagonal
bool isSolution(const Board& board);

// Finds every solution for a board, one at a time, by backtracking.
//
// Queens are placed row by row. When a row has no safe square left, the solver
// goes back to the previous row and moves that queen to its next safe square.
class Solver {
public:
    explicit Solver(std::size_t size);  // Throws std::invalid_argument for 0

    // The next solution, or nothing when there are no more
    std::optional<Board> next();

    // How many queens have been placed so far, including those taken back
    std::uint64_t placements() const { return placements_; }

private:
    bool isSafe(std::size_t column) const;
    void place(std::size_t column);
    std::size_t takeBack();  // Returns the column that the queen was in

    std::size_t size_;
    Board queens_;  // Used as a stack: the last queen placed is the first to move

    // Which lines are taken. Squares on the same diagonal have the same row
    // plus column, or the same row minus column, so each check is one lookup.
    std::vector<bool> columns_;
    std::vector<bool> risingDiagonals_;
    std::vector<bool> fallingDiagonals_;

    std::uint64_t placements_ = 0;
    bool isFinished_ = false;
};

// One solution for a board of any size, from a known pattern instead of a
// search. Returns nothing for sizes 2 and 3, which have no solution, and for 0.
std::optional<Board> solveByPattern(std::size_t size);

// The number of solutions. Counts reflections and rotations separately. Throws
// std::invalid_argument for 0 and for sizes over 32, which would take years.
std::uint64_t countSolutions(std::size_t size);

#endif
