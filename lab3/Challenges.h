#pragma once
#include "Progress.h"
#include "Exceptions.h"
#include <algorithm>
#include <string>

class MoveGoal {
    int target=5;
    int progress=0;
    bool paid=false;
public:
    void update(const Board& board);
    void redeem(Wallet& wallet);
};

class TileGoal {
    Number target=32;
    bool reached=false;
    bool paid=false;
public:
    void inspect(const Board& board);
    void redeem(Wallet& wallet);
};

class Shop {
    int purchases=0;
    int hintPrice=10;
    int undoPrice=20;
public:
    void sellHint(HintBooster& booster,Wallet& wallet);
    void sellUndo(UndoBooster& booster,Wallet& wallet);
};

class GameClock {
    int seconds=0;
    int limit=120;
    bool paused=false;
public:
    void tick(int elapsed);
    void pause(bool value);
};

class TimedChallenge {
    GameClock clock;
    Number target=64;
    bool finished=false;
public:
    void tick(int seconds);
    bool finish(const Board& board);
};

class Energy {
    int current=5;
    int maximum=5;
    int spent=0;
public:
    void spend();
    void refill(int amount);
};

class EnergyShop {
    int price=15;
    int quantity=2;
    int sales=0;
public:
    void purchase(Energy& energy,Wallet& wallet);
    void discount(int amount);
};

class Tutorial {
    int step=0;
    int total=3;
    bool skipped=false;
public:
    void observe(const Board& board);
    void skip();
};
