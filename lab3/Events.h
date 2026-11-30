#pragma once
#include "Training.h"
#include "Exceptions.h"
#include <algorithm>
#include <string>

class PersonalBest {
    Number score=0;
    int moves=0;
    int improvements=0;
public:
    bool update(const Board& board);
    double efficiency() const;
};

class PracticeMode {
    Board board{42};
    int attempts=0;
    int resets=0;
public:
    Number tryMove(const std::vector<Cell>& path);
    void restart();
};

class ChallengeTicket {
    int price=5;
    int tickets=0;
    int used=0;
public:
    void purchase(Wallet& wallet);
    void redeem();
};

class DailyChallenge {
    ScoreGoal goal;
    int day=-1;
    bool active=false;
public:
    void open(int value);
    void submit(const Board& board);
};

class RewardBundle {
    int coins=10;
    bool opened=false;
    int opens=0;
public:
    void open(Wallet& wallet);
    void upgrade(int amount);
};

class Season {
    int number=1;
    int games=0;
    Leaderboard leaderboard;
public:
    void submit(const Board& board);
    void renew();
};

class ProgressReport {
    ScoreRecord scores;
    TileStatistics tiles;
    int reports=0;
public:
    void collect(const Board& board);
    double combinedAverage() const;
};

class PuzzleAccount {
    PlayerProfile profile;
    Wallet wallet;
    Energy energy;
public:
    void start();
    void finish(const Board& board);
};
