#include "PlayerTools.h"

void Wallet::credit(int amount) {
    if(amount<=0) throw InvalidAmount();
    coins+=amount;
    earned+=amount;
}

void Wallet::pay(int amount) {
    if(amount<=0) throw InvalidAmount();
    if(amount>coins) throw InsufficientCoins();
    coins-=amount;
    spent+=amount;
}

void ScoreRecord::record(const Board& board) {
    best=std::max(best,board.points());
    total+=board.points();
    ++games;
}

Number ScoreRecord::average() const {
    return games ? total/games : 0;
}

void MoveHistory::remember(const Board& board) {
    if(snapshots.size()==static_cast<size_t>(capacity)) { snapshots.erase(snapshots.begin());
    ++discarded;
    } snapshots.push_back(board);
}

void MoveHistory::undo(Board& board) {
    if(snapshots.empty()) throw NoUndo();
    board=snapshots.back();
    snapshots.pop_back();
}

bool HintFinder::find(const Board& board) {
    ++searches;
    for(int i=0;i<25;++i) for(int j=0;j<25;++j) { Cell a{i/5,i%5}, b{j/5,j%5};
    if(board.adjacent(a,b)&&board.at(a)==board.at(b)) { first=a;
    second=b;
    return true;
    } } return false;
}

std::vector<Cell> HintFinder::path() const {
    if(searches==0) throw NoHint();
    return {first,second};
}

void HintBooster::buy(Wallet& wallet) {
    wallet.pay(price);
    ++stock;
}

void HintBooster::use(HintFinder& hint,const Board& board) {
    if(stock==0) throw NoBooster();
    if(!hint.find(board)) throw NoHint();
    --stock;
    ++used;
}

void UndoBooster::buy(Wallet& wallet) {
    wallet.pay(price);
    ++stock;
}

void UndoBooster::use(MoveHistory& history,Board& board) {
    if(stock==0) throw NoBooster();
    history.undo(board);
    --stock;
    ++used;
}

bool Level::check(const Board& board) {
    completed=board.points()>=target;
    return completed;
}

void Level::advance() {
    if(!completed) throw LevelLocked();
    ++number;
    target*=2;
    completed=false;
}

void DailyReward::claim(int day,Wallet& wallet) {
    if(day<=lastDay) throw AlreadyClaimed();
    streak=day==lastDay+1?streak+1:1;
    wallet.credit(base*streak);
    lastDay=day;
}

void DailyReward::expire(int day) {
    if(day>lastDay+1) streak=0;
}
