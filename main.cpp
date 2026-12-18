#include "Solver.h"

#include <charconv>
#include <cstddef>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <system_error>

namespace {

constexpr std::size_t kMaxSearched = 20;  // Searching can take very long on larger boards
constexpr std::size_t kMaxDrawn = 40;
constexpr std::size_t kMaxSize = 1000000;
constexpr std::size_t kMaxListed = 8;
constexpr std::size_t kMaxCounted = 15;  // Takes a second or two. Each size after that takes several times longer

void showHelp() {
    std::cout << "  8          place 8 queens on an 8x8 board\n"
              << "  all 6      show every solution, for boards up to " << kMaxListed << "\n"
              << "  count 10   count the solutions, for boards up to " << kMaxCounted << "\n"
              << "  help       show this list\n"
              << "  quit       stop\n";
}

void draw(const Board& board) {
    for (const std::size_t queen : board) {
        for (std::size_t column = 0; column < board.size(); ++column) {
            std::cout << (column == 0 ? "" : " ") << (column == queen ? 'Q' : '.');
        }
        std::cout << "\n";
    }
}

void solve(std::size_t size) {
    std::string method;
    std::optional<Board> board;
    if (size <= kMaxSearched) {
        Solver solver(size);
        board = solver.next();
        method = "Found by backtracking, after placing a queen " + std::to_string(solver.placements()) +
                 (solver.placements() == 1 ? " time" : " times");
    } else {
        board = solveByPattern(size);
        method = "Found from a known pattern, because searching could take too long";
    }
    if (!board) {
        std::cout << "There is no solution for a " << size << "x" << size << " board.\n";
        return;
    }
    if (size <= kMaxDrawn) {
        draw(*board);
    } else {
        std::cout << "The board is too large to draw.\n";
    }
    std::cout << method << ".\n"
              << (isSolution(*board) ? "Checked: no queens attack each other.\n" : "Error: this solution is wrong.\n");
}

void showAll(std::size_t size) {
    Solver solver(size);
    std::size_t count = 0;
    while (const std::optional<Board> board = solver.next()) {
        ++count;
        std::cout << (count == 1 ? "" : "\n") << "Solution " << count << "\n";
        draw(*board);
    }
    std::cout << (count == 0 ? "" : "\n") << "Solutions: " << count << "\n";
}

// Reads a whole number from 1 to the limit, or explains what is allowed
std::optional<std::size_t> readSize(const std::string& word, std::size_t limit) {
    std::size_t size = 0;
    const char* const end = word.data() + word.size();
    const auto [stop, error] = std::from_chars(word.data(), end, size);
    if (word.empty() || error != std::errc() || stop != end || size < 1 || size > limit) {
        std::cout << "Please enter a whole number from 1 to " << limit << ".\n";
        return std::nullopt;
    }
    return size;
}

}  // namespace

int main() {
    std::cout << "Place queens on a chessboard so that none of them attack each other\n";
    showHelp();

    std::string line;
    while (std::cout << "\n> " << std::flush && std::getline(std::cin, line)) {
        std::istringstream words(line);
        std::string command;
        std::string argument;
        words >> command >> argument;

        if (command == "quit") {
            return 0;
        } else if (command == "help") {
            showHelp();
        } else if (command == "all") {
            if (const auto size = readSize(argument, kMaxListed)) {
                showAll(*size);
            }
        } else if (command == "count") {
            if (const auto size = readSize(argument, kMaxCounted)) {
                std::cout << "Solutions: " << countSolutions(*size) << "\n";
            }
        } else if (!command.empty()) {
            if (const auto size = readSize(command, kMaxSize)) {
                solve(*size);
            }
        }
    }
    std::cout << "\n";
    return 0;
}
