#include "Game.h"

void PuzzleGame::finish(const Board& board) {
    account.finish(board);
    statistics.finish(board);
}

void PuzzleGame::move(const std::vector<Cell>& path,Number value) {
    statistics.move(path,value);
}
