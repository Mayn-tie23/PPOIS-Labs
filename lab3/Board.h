#pragma once
#include <vector>
#include <stdexcept>
#include <random>
#include <cstdint>
using Number = std::uint64_t;
struct Cell { int row; int column; };
class Board {
    static constexpr int side = 5;
    static constexpr Number limit = Number{1} << 60;
    std::vector<Number> tiles;
    std::mt19937 random;
    Number score = 0;
    int moves = 0;
    int index(Cell cell) const;
    Number nextTile();
public:
    Board(unsigned seed = std::random_device{}());
    Number at(Cell cell) const;
    Number points() const { return score; }
    int moveCount() const { return moves; }
    int size() const { return side; }
    bool adjacent(Cell first, Cell second) const;
    Number merge(const std::vector<Cell>& path);
    bool hasMove() const;
};
