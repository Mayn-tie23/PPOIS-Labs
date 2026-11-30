#include "Progress.h"

void Achievement::evaluate(const Board& board) {
    if(board.points()>=target) unlocked=true;
}

void Achievement::claim(Wallet& wallet) {
    if(!unlocked||claimed) throw RewardUnavailable();
    wallet.credit(10);
    claimed=true;
}

void PlayerProfile::rename(const std::string& value) {
    if(value.empty()) throw InvalidName();
    name=value;
}

void PlayerProfile::finish(const Board& board) {
    scores.record(board);
    ++sessions;
}

void Leaderboard::submit(const Board& board) {
    scores.push_back(board.points());
    std::sort(scores.rbegin(),scores.rend());
    if(scores.size()>static_cast<size_t>(capacity)) scores.pop_back();
    ++submissions;
}

int Leaderboard::rank(Number score) const {
    return 1+static_cast<int>(std::count_if(scores.begin(),scores.end(),[score](Number value){return value>score;}));
}

Number Session::play(const std::vector<Cell>& path) {
    if(!active) throw SessionClosed();
    Board before=current;
    Number result=current.merge(path);
    history.remember(before);
    return result;
}

void Session::close(PlayerProfile& profile) {
    if(!active) throw SessionClosed();
    profile.finish(current);
    active=false;
}

void MoveBudget::consume() {
    if(remaining==0) throw MoveLimit();
    --remaining;
    ++used;
}

void MoveBudget::reward(const Board& board) {
    if(board.points()>=32) remaining+=bonus;
}

void Combo::update(Number merged) {
    streak=merged>=threshold?streak+1:0;
    longest=std::max(longest,streak);
}

void Combo::reward(Wallet& wallet) {
    if(streak>=3) { wallet.credit(streak);
    streak=0;
    }
}

void TileStatistics::scan(const Board& board) {
    largest=sum=0;
    count=0;
    for(int i=0;i<25;++i) { Number value=board.at({i/5,i%5});
    largest=std::max(largest,value);
    sum+=value;
    ++count;
    }
}

double TileStatistics::mean() const {
    return count?static_cast<double>(sum)/count:0;
}

void ScoreGoal::update(const Board& board) {
    progress=board.points();
}

void ScoreGoal::redeem(Wallet& wallet) {
    if(progress<target||rewarded) throw RewardUnavailable();
    wallet.credit(15);
    rewarded=true;
}
