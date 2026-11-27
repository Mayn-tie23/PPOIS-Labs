#pragma once
#include "Events.h"
#include "Exceptions.h"
#include <algorithm>
#include <string>

class BoosterPack {
    HintBooster hints;
    UndoBooster undos;
    int packs=0;
public:
    void purchase(Wallet& wallet);
    void hint(HintFinder& finder,const Board& board);
};

class MoveReview {
    ChainStatistics chains;
    Combo combo;
    int reviews=0;
public:
    void record(const std::vector<Cell>& path,Number result);
    void reward(Wallet& wallet);
};

class GameMode {
    Difficulty difficulty;
    MoveBudget budget;
    int completed=0;
public:
    void accept(const Board& board);
    void nextRound();
};

class TrainingPlan {
    Tutorial tutorial;
    PracticeMode practice;
    int lessons=0;
public:
    void exercise(const std::vector<Cell>& path);
    void restart();
};

class RewardCenter {
    DailyReward daily;
    CoinReward mergeReward;
    int claims=0;
public:
    void login(int day,Wallet& wallet);
    void merged(Number value,Wallet& wallet);
};

class ChallengeHub {
    DailyChallenge daily;
    Tournament tournament;
    int submissions=0;
public:
    void dailyEntry(int day,const Board& board);
    void tournamentEntry(const Board& board);
};

class PuzzleArchive {
    BoardSnapshot snapshot;
    Replay replay;
    int saves=0;
public:
    void save(const Board& board);
    void load(Board& board);
};

class GameStatistics {
    PersonalBest best;
    MoveReview review;
    ScoreRecord scores;
public:
    void finish(const Board& board);
    void move(const std::vector<Cell>& path,Number value);
};
