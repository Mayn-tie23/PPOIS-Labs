#pragma once
#include "Challenges.h"
#include "Exceptions.h"
#include <algorithm>
#include <string>

class GameSettings {
    bool sound=true;
    bool vibration=true;
    int volume=50;
public:
    void mute();
    void adjustVolume(int value);
};

class Difficulty {
    int tier=1;
    Number target=32;
    int moveLimit=20;
public:
    void increase();
    bool qualifies(const Board& board) const;
};

class BoardSnapshot {
    Board saved{42};
    bool available=false;
    int restores=0;
public:
    void capture(const Board& board);
    void restore(Board& board);
};

class Replay {
    std::vector<std::vector<Cell>> paths;
    unsigned seed=42;
    int runs=0;
public:
    void record(const std::vector<Cell>& path);
    Board reproduce();
};

class ChainStatistics {
    int longest=0;
    int total=0;
    int chains=0;
public:
    void record(const std::vector<Cell>& path);
    double average() const;
};

class CoinReward {
    int rate=8;
    int cap=20;
    int issued=0;
public:
    void award(Number merged,Wallet& wallet);
    void increaseCap(int amount);
};

class LoginStreak {
    int last=-1;
    int days=0;
    int longest=0;
public:
    void visit(int day);
    void bonus(Wallet& wallet);
};

class Tournament {
    Leaderboard ranking;
    int entries=0;
    int capacity=3;
public:
    void enter(const Board& board);
    void payout(Number score,Wallet& wallet);
};
