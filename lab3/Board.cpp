#include "Board.h"
#include "Exceptions.h"
#include <algorithm>
#include <cmath>
#include <limits>
Board::Board(unsigned seed) : tiles(side * side), random(seed) {
    for (auto& tile : tiles) tile = nextTile();
}
Number Board::nextTile() { return Number{2} << (random() % 3); }
int Board::index(Cell cell) const {
    if (cell.row < 0 || cell.row >= side || cell.column < 0 || cell.column >= side)
        throw std::out_of_range("Cell outside board");
    return cell.row * side + cell.column;
}
Number Board::at(Cell cell) const { return tiles.at(index(cell)); }
bool Board::adjacent(Cell first, Cell second) const {
    index(first); index(second);
    return (first.row != second.row || first.column != second.column) &&
        std::abs(first.row - second.row) <= 1 && std::abs(first.column - second.column) <= 1;
}
Number Board::merge(const std::vector<Cell>& path) {
    if (path.size() < 2) throw std::invalid_argument("Select at least two cells");
    std::vector<int> selected;
    Number sum = 0;
    Number previous = at(path.front());
    for (const auto& cell : path) {
        int position = index(cell);
        if (std::find(selected.begin(), selected.end(), position) != selected.end())
            throw std::invalid_argument("Repeated cell");
        Number value = at(cell);
        if (value != previous && value != previous * 2) throw InvalidChain();
        if (selected.empty() == false && !adjacent(path[selected.size()-1], cell))
            throw std::invalid_argument("Cells must touch");
        if (sum > limit - value) throw std::overflow_error("Tile limit reached");
        sum += value; previous = value; selected.push_back(position);
    }
    if (at(path[0]) != at(path[1])) throw std::invalid_argument("First two numbers must match");
    Number result = 2;
    while (result < sum) result *= 2;
    if (score > std::numeric_limits<Number>::max() - result) throw std::overflow_error("Score limit reached");
    for (int position : selected) tiles[position] = nextTile();
    tiles[selected.back()] = result;
    score += result; ++moves;
    return result;
}
bool Board::hasMove() const {
    for (int row = 0; row < side; ++row)
        for (int column = 0; column < side; ++column)
            for (int other = 0; other < side * side; ++other) {
                Cell first{row,column}, second{other/side,other%side};
                if (adjacent(first,second) && at(first)==at(second) && at(first)<=limit/2) return true;
            }
    return false;
}
