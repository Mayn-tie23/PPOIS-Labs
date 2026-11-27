#pragma once
#include "PlayerTools.h"
#include "Exceptions.h"
#include <algorithm>
#include <string>

class Achievement {
    Number target=16;
    bool unlocked=false;
    bool claimed=false;
public:
    void evaluate(const Board& board);
    void claim(Wallet& wallet);
};

class PlayerProfile {
    std::string name="Player";
    int sessions=0;
    ScoreRecord scores;
public:
    void rename(const std::string& value);
    void finish(const Board& board);
};

class Leaderboard {
    std::vector<Number> scores;
    int capacity=5;
    int submissions=0;
public:
    void submit(const Board& board);
    int rank(Number score) const;
};

class Session {
    Board current{42};
    MoveHistory history;
    bool active=true;
public:
    Number play(const std::vector<Cell>& path);
    void close(PlayerProfile& profile);
};

class MoveBudget {
    int remaining=20;
    int bonus=3;
    int used=0;
public:
    void consume();
    void reward(const Board& board);
};

class Combo {
    int streak=0;
    int longest=0;
    Number threshold=16;
public:
    void update(Number merged);
    void reward(Wallet& wallet);
};

class TileStatistics {
    Number largest=0;
    Number sum=0;
    int count=0;
public:
    void scan(const Board& board);
    double mean() const;
};

class ScoreGoal {
    Number target=64;
    Number progress=0;
    bool rewarded=false;
public:
    void update(const Board& board);
    void redeem(Wallet& wallet);
};
