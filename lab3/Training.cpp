#include "Training.h"

void GameSettings::mute() {
    sound=false;
    volume=0;
}

void GameSettings::adjustVolume(int value) {
    if(value<0||value>100) throw InvalidAmount();
    volume=value;
    sound=value>0;
}

void Difficulty::increase() {
    ++tier;
    target*=2;
    moveLimit=std::max(5,moveLimit-1);
}

bool Difficulty::qualifies(const Board& board) const {
    return board.points()>=target&&board.moveCount()<=moveLimit;
}

void BoardSnapshot::capture(const Board& board) {
    saved=board;
    available=true;
}

void BoardSnapshot::restore(Board& board) {
    if(!available) throw NoUndo();
    board=saved;
    ++restores;
}

void Replay::record(const std::vector<Cell>& path) {
    if(path.size()<2) throw InvalidAmount();
    paths.push_back(path);
}

Board Replay::reproduce() {
    Board result(seed);
    for(const auto& path:paths) result.merge(path);
    ++runs;
    return result;
}

void ChainStatistics::record(const std::vector<Cell>& path) {
    int length=static_cast<int>(path.size());
    longest=std::max(longest,length);
    total+=length;
    ++chains;
}

double ChainStatistics::average() const {
    return chains?static_cast<double>(total)/chains:0;
}

void CoinReward::award(Number merged,Wallet& wallet) {
    int amount=static_cast<int>(std::min<Number>(cap,merged/rate));
    if(amount>0) { wallet.credit(amount);
    issued+=amount;
    }
}

void CoinReward::increaseCap(int amount) {
    if(amount<=0) throw InvalidAmount();
    cap+=amount;
}

void LoginStreak::visit(int day) {
    if(day<=last) return;
    days=day==last+1?days+1:1;
    longest=std::max(longest,days);
    last=day;
}

void LoginStreak::bonus(Wallet& wallet) {
    if(days>=7) { wallet.credit(7);
    days=0;
    }
}

void Tournament::enter(const Board& board) {
    if(entries>=capacity) throw SessionClosed();
    ranking.submit(board);
    ++entries;
}

void Tournament::payout(Number score,Wallet& wallet) {
    if(entries==capacity&&ranking.rank(score)==1) wallet.credit(25);
}
