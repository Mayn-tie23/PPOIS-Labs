#include "Challenges.h"

void MoveGoal::update(const Board& board) {
    progress=board.moveCount();
}

void MoveGoal::redeem(Wallet& wallet) {
    if(progress<target||paid) throw RewardUnavailable();
    wallet.credit(5);
    paid=true;
}

void TileGoal::inspect(const Board& board) {
    for(int i=0;i<25;++i) if(board.at({i/5,i%5})>=target) reached=true;
}

void TileGoal::redeem(Wallet& wallet) {
    if(!reached||paid) throw RewardUnavailable();
    wallet.credit(8);
    paid=true;
}

void Shop::sellHint(HintBooster& booster,Wallet& wallet) {
    booster.buy(wallet);
    ++purchases;
}

void Shop::sellUndo(UndoBooster& booster,Wallet& wallet) {
    booster.buy(wallet);
    ++purchases;
}

void GameClock::tick(int elapsed) {
    if(elapsed<0) throw InvalidAmount();
    if(!paused) seconds+=elapsed;
}

void GameClock::pause(bool value) {
    paused=value;
}

void TimedChallenge::tick(int seconds) {
    if(!finished) clock.tick(seconds);
}

bool TimedChallenge::finish(const Board& board) {
    finished=true;
    return board.points()>=target;
}

void Energy::spend() {
    if(current==0) throw MoveLimit();
    --current;
    ++spent;
}

void Energy::refill(int amount) {
    if(amount<=0) throw InvalidAmount();
    current=std::min(maximum,current+amount);
}

void EnergyShop::purchase(Energy& energy,Wallet& wallet) {
    wallet.pay(price);
    energy.refill(quantity);
    ++sales;
}

void EnergyShop::discount(int amount) {
    if(amount<=0||amount>=price) throw InvalidAmount();
    price-=amount;
}

void Tutorial::observe(const Board& board) {
    if(!skipped&&board.moveCount()>step&&step<total) ++step;
}

void Tutorial::skip() {
    skipped=true;
    step=total;
}
