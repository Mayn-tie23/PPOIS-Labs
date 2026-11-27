#pragma once
#include "Board.h"
#include "Exceptions.h"
#include <algorithm>
#include <string>

class Wallet {
    int coins=100;
    int earned=0;
    int spent=0;
public:
    int balance() const { return coins; }
    void credit(int amount);
    void pay(int amount);
};

class ScoreRecord {
    Number best=0;
    Number total=0;
    int games=0;
public:
    void record(const Board& board);
    Number average() const;
};

class MoveHistory {
    std::vector<Board> snapshots;
    int capacity=5;
    int discarded=0;
public:
    void remember(const Board& board);
    void undo(Board& board);
};

class HintFinder {
    Cell first{0,0};
    Cell second{0,0};
    int searches=0;
public:
    bool find(const Board& board);
    std::vector<Cell> path() const;
};

class HintBooster {
    int stock=2;
    int price=10;
    int used=0;
public:
    void buy(Wallet& wallet);
    void use(HintFinder& hint,const Board& board);
};

class UndoBooster {
    int stock=1;
    int price=20;
    int used=0;
public:
    void buy(Wallet& wallet);
    void use(MoveHistory& history,Board& board);
};

class Level {
    int number=1;
    Number target=32;
    bool completed=false;
public:
    bool check(const Board& board);
    void advance();
};

class DailyReward {
    int lastDay=-1;
    int streak=0;
    int base=5;
public:
    void claim(int day,Wallet& wallet);
    void expire(int day);
};
