#include "GameSystems.h"

void BoosterPack::purchase(Wallet& wallet) {
    if(wallet.balance()<30) throw InsufficientCoins();
    hints.buy(wallet);
    undos.buy(wallet);
    ++packs;
}

void BoosterPack::hint(HintFinder& finder,const Board& board) {
    hints.use(finder,board);
}

void MoveReview::record(const std::vector<Cell>& path,Number result) {
    chains.record(path);
    combo.update(result);
    ++reviews;
}

void MoveReview::reward(Wallet& wallet) {
    combo.reward(wallet);
}

void GameMode::accept(const Board& board) {
    budget.consume();
    if(difficulty.qualifies(board)) ++completed;
}

void GameMode::nextRound() {
    difficulty.increase();
    budget=MoveBudget();
}

void TrainingPlan::exercise(const std::vector<Cell>& path) {
    practice.tryMove(path);
    ++lessons;
}

void TrainingPlan::restart() {
    practice.restart();
    tutorial=Tutorial();
    lessons=0;
}

void RewardCenter::login(int day,Wallet& wallet) {
    daily.claim(day,wallet);
    ++claims;
}

void RewardCenter::merged(Number value,Wallet& wallet) {
    mergeReward.award(value,wallet);
}

void ChallengeHub::dailyEntry(int day,const Board& board) {
    daily.open(day);
    daily.submit(board);
    ++submissions;
}

void ChallengeHub::tournamentEntry(const Board& board) {
    tournament.enter(board);
    ++submissions;
}

void PuzzleArchive::save(const Board& board) {
    snapshot.capture(board);
    ++saves;
}

void PuzzleArchive::load(Board& board) {
    snapshot.restore(board);
}

void GameStatistics::finish(const Board& board) {
    best.update(board);
    scores.record(board);
}

void GameStatistics::move(const std::vector<Cell>& path,Number value) {
    review.record(path,value);
}
