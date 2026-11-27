#pragma once
#include "GameSystems.h"
#include "Exceptions.h"
#include <algorithm>
#include <string>

class PuzzleGame {
    PuzzleAccount account;
    RewardCenter rewards;
    GameStatistics statistics;
public:
    void finish(const Board& board);
    void move(const std::vector<Cell>& path,Number value);
};
