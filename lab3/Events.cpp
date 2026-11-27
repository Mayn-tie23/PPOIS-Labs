#include "Events.h"

bool PersonalBest::update(const Board& board) {
    if(board.points()<=score) return false;
    score=board.points();
    moves=board.moveCount();
    ++improvements;
    return true;
}

double PersonalBest::efficiency() const {
    return moves?static_cast<double>(score)/moves:0;
}

Number PracticeMode::tryMove(const std::vector<Cell>& path) {
    ++attempts;
    return board.merge(path);
}

void PracticeMode::restart() {
    board=Board(42);
    ++resets;
}

void ChallengeTicket::purchase(Wallet& wallet) {
    wallet.pay(price);
    ++tickets;
}

void ChallengeTicket::redeem() {
    if(tickets==0) throw NoBooster();
    --tickets;
    ++used;
}

void DailyChallenge::open(int value) {
    if(value<=day) throw AlreadyClaimed();
    day=value;
    goal=ScoreGoal();
    active=true;
}

void DailyChallenge::submit(const Board& board) {
    if(!active) throw SessionClosed();
    goal.update(board);
}

void RewardBundle::open(Wallet& wallet) {
    if(opened) throw AlreadyClaimed();
    wallet.credit(coins);
    opened=true;
    ++opens;
}

void RewardBundle::upgrade(int amount) {
    if(opened||amount<=0) throw InvalidAmount();
    coins+=amount;
}

void Season::submit(const Board& board) {
    leaderboard.submit(board);
    ++games;
}

void Season::renew() {
    ++number;
    games=0;
    leaderboard=Leaderboard();
}

void ProgressReport::collect(const Board& board) {
    scores.record(board);
    tiles.scan(board);
    ++reports;
}

double ProgressReport::combinedAverage() const {
    return scores.average()+tiles.mean();
}

void PuzzleAccount::start() {
    energy.spend();
}

void PuzzleAccount::finish(const Board& board) {
    profile.finish(board);
    if(board.points()>0) wallet.credit(1);
}
