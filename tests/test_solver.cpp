#include "../Solver.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool passed, const std::string& name) {
    std::cout << (passed ? "pass  " : "FAIL  ") << name << "\n";
    failures += passed ? 0 : 1;
}

// Compares every pair of queens. Slower than isSolution, but plainly correct.
bool hasNoAttacks(const Board& board) {
    for (std::size_t a = 0; a < board.size(); ++a) {
        for (std::size_t b = a + 1; b < board.size(); ++b) {
            const std::size_t distance = board[a] > board[b] ? board[a] - board[b] : board[b] - board[a];
            if (board[a] >= board.size() || board[b] >= board.size() || distance == 0 || distance == b - a) {
                return false;
            }
        }
    }
    return true;
}

// The number of solutions for boards from 1 to 12 (sequence A000170 in the OEIS)
const std::vector<std::uint64_t> kKnownCounts = {1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200};

void testChecking() {
    check(isSolution({1, 3, 0, 2}), "accepts a solution");
    check(!isSolution({0, 0, 3, 1}), "notices a shared column");
    check(!isSolution({0, 1, 3, 2}), "notices queens that are diagonal neighbors");
    check(!isSolution({2, 4, 1, 3, 0, 6, 5}) && !isSolution({0, 2, 4, 1, 5, 3}), "notices queens that are further apart on a diagonal");
    check(!isSolution({1, 3, 0, 4}), "notices a queen outside the board");

    // Every way of putting one queen in each row of a 6x6 board
    bool agrees = true;
    for (std::size_t code = 0; code < 46656; ++code) {
        Board board;
        for (std::size_t rest = code; board.size() < 6; rest /= 6) {
            board.push_back(rest % 6);
        }
        agrees = agrees && isSolution(board) == hasNoAttacks(board);
    }
    check(agrees, "agrees with comparing every pair, for all 46,656 boards of 6 queens");
}

void testBacktracking() {
    bool valid = true;
    for (std::size_t size = 4; size <= 20; ++size) {
        Solver solver(size);
        const auto board = solver.next();
        valid = valid && board && board->size() == size && hasNoAttacks(*board);
    }
    check(valid, "solves every board from 4 to 20");

    bool complete = true;
    for (std::size_t size = 1; size <= 10; ++size) {
        Solver solver(size);
        std::set<Board> found;
        std::size_t count = 0;
        while (const auto board = solver.next()) {
            complete = complete && hasNoAttacks(*board);
            found.insert(*board);
            ++count;
        }
        complete = complete && count == kKnownCounts[size - 1] && found.size() == count && !solver.next();
    }
    check(complete, "finds every solution once, for boards up to 10");
}

void testCounting() {
    bool passed = true;
    for (std::size_t size = 1; size <= kKnownCounts.size(); ++size) {
        passed = passed && countSolutions(size) == kKnownCounts[size - 1];
    }
    check(passed, "counts match the published numbers, for boards up to 12");
}

void testPattern() {
    bool passed = solveByPattern(1) == Board{0} && !solveByPattern(0) && !solveByPattern(2) && !solveByPattern(3);
    for (std::size_t size = 4; size <= 300; ++size) {
        const auto board = solveByPattern(size);
        passed = passed && board && board->size() == size && hasNoAttacks(*board);
    }
    check(passed, "the pattern works for every board up to 300");
    for (std::size_t size = 301; size <= 3000; ++size) {
        passed = passed && isSolution(*solveByPattern(size));
    }
    check(passed && isSolution(*solveByPattern(1000000)), "and for every board up to 3,000, and for 1,000,000");
}

void testLimits() {
    int errors = 0;
    try {
        Solver solver(0);
    } catch (const std::invalid_argument&) {
        ++errors;
    }
    for (const std::size_t size : {std::size_t{0}, std::size_t{33}}) {
        try {
            countSolutions(size);
        } catch (const std::invalid_argument&) {
            ++errors;
        }
    }
    check(errors == 3, "rejects sizes it can't handle");
}

}  // namespace

int main() {
    testChecking();
    testBacktracking();
    testCounting();
    testPattern();
    testLimits();
    std::cout << (failures == 0 ? "\nAll tests passed\n" : "\nSome tests failed\n");
    return failures == 0 ? 0 : 1;
}
