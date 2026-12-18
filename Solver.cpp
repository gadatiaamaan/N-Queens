#include "Solver.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

bool isSolution(const Board& board) {
    const std::size_t size = board.size();
    std::vector<bool> columns(size);
    std::vector<bool> rising(2 * size);
    std::vector<bool> falling(2 * size);
    for (std::size_t row = 0; row < size; ++row) {
        const std::size_t column = board[row];
        if (column >= size || columns[column] || rising[row + column] || falling[row + size - column]) {
            return false;
        }
        columns[column] = rising[row + column] = falling[row + size - column] = true;
    }
    return true;
}

Solver::Solver(std::size_t size)
    : size_(size), columns_(size), risingDiagonals_(2 * size), fallingDiagonals_(2 * size) {
    if (size == 0) {
        throw std::invalid_argument("A board needs at least 1 row");
    }
}

bool Solver::isSafe(std::size_t column) const {
    const std::size_t row = queens_.size();
    return !columns_[column] && !risingDiagonals_[row + column] && !fallingDiagonals_[row + size_ - column];
}

void Solver::place(std::size_t column) {
    const std::size_t row = queens_.size();
    columns_[column] = risingDiagonals_[row + column] = fallingDiagonals_[row + size_ - column] = true;
    queens_.push_back(column);
    ++placements_;
}

std::size_t Solver::takeBack() {
    const std::size_t column = queens_.back();
    queens_.pop_back();
    const std::size_t row = queens_.size();
    columns_[column] = risingDiagonals_[row + column] = fallingDiagonals_[row + size_ - column] = false;
    return column;
}

std::optional<Board> Solver::next() {
    if (isFinished_) {
        return std::nullopt;
    }
    // After a solution, carry on as if its last queen had failed
    std::size_t column = queens_.empty() ? 0 : takeBack() + 1;
    while (true) {
        while (column < size_ && !isSafe(column)) {
            ++column;
        }
        if (column < size_) {
            place(column);
            if (queens_.size() == size_) {
                return queens_;
            }
            column = 0;
        } else if (queens_.empty()) {
            isFinished_ = true;
            return std::nullopt;
        } else {
            column = takeBack() + 1;
        }
    }
}

// Puts queens on the even columns and then the odd ones, each a knight's move
// from the last. Some sizes leave queens attacking each other where the two
// halves meet, so a few odd columns change places, depending on the remainder.
std::optional<Board> solveByPattern(std::size_t size) {
    if (size == 0 || size == 2 || size == 3) {
        return std::nullopt;
    }
    Board even;  // Counting from 1, as the pattern is usually written
    Board odd;
    for (std::size_t column = 1; column <= size; ++column) {
        (column % 2 == 0 ? even : odd).push_back(column);
    }

    const std::size_t remainder = size % 12;
    if (remainder == 2) {
        std::swap(odd[0], odd[1]);                            // 3, 1, 5, 7, ...
        std::rotate(odd.begin() + 2, odd.begin() + 3, odd.end());  // 3, 1, 7, ..., 5
    } else if (remainder == 3 || remainder == 9) {
        std::rotate(even.begin(), even.begin() + 1, even.end());  // 4, 6, ..., 2
        std::rotate(odd.begin(), odd.begin() + 2, odd.end());     // 5, 7, ..., 1, 3
    } else if (remainder == 8) {
        for (std::size_t i = 0; i + 1 < odd.size(); i += 2) {
            std::swap(odd[i], odd[i + 1]);  // 3, 1, 7, 5, ...
        }
    }

    Board board = std::move(even);
    board.insert(board.end(), odd.begin(), odd.end());
    for (std::size_t& column : board) {
        --column;
    }
    return board;
}

namespace {

// Each bit stands for a column. Moving down a row shifts the squares under
// attack along one diagonal to the left, and along the other to the right.
std::uint64_t countFrom(std::uint64_t all, std::uint64_t columns, std::uint64_t left, std::uint64_t right) {
    if (columns == all) {
        return 1;
    }
    std::uint64_t count = 0;
    std::uint64_t safe = all & ~(columns | left | right);
    while (safe != 0) {
        const std::uint64_t square = safe & (~safe + 1);  // The lowest bit that is set
        safe ^= square;
        count += countFrom(all, columns | square, (left | square) << 1, (right | square) >> 1);
    }
    return count;
}

}  // namespace

std::uint64_t countSolutions(std::size_t size) {
    if (size == 0 || size > 32) {
        throw std::invalid_argument("Solutions can be counted for boards from 1 to 32");
    }
    return countFrom((std::uint64_t{1} << size) - 1, 0, 0, 0);
}
