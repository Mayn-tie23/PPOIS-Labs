#include "Game.h"
#include <iostream>
#include <stdexcept>

#define CHECK(x) do { if (!(x)) throw std::runtime_error(#x); } while (false)

template<class E, class F>
void fails(F function) {
    try { function(); }
    catch (const E&) { return; }
    throw std::runtime_error("Expected exception");
}

void testWallet() {
    Wallet wallet;
    wallet.credit(20); wallet.pay(10);
    CHECK(wallet.balance() == 110);
    fails<InvalidAmount>([&] { wallet.credit(0); });
    fails<InvalidAmount>([&] { wallet.pay(0); });
    fails<InsufficientCoins>([&] { wallet.pay(999); });
}
void testScoreRecord(const Board& board) {
    ScoreRecord record;
    CHECK(record.average() == 0);
    record.record(board);
    CHECK(record.average() == board.points());
}
void testMoveHistory(const Board& original) {
    Board board = original;
    MoveHistory history;
    fails<NoUndo>([&] { history.undo(board); });
    for (int i = 0; i < 6; ++i) history.remember(board);
    history.undo(board);
}
void testHintFinder(const Board& board) {
    HintFinder hint;
    fails<NoHint>([&] { hint.path(); });
    CHECK(hint.find(board));
    CHECK(hint.path().size() == 2);
}
void testHintBooster(const Board& board) {
    HintBooster booster; Wallet wallet; HintFinder hint;
    booster.buy(wallet);
    for (int i = 0; i < 3; ++i) booster.use(hint, board);
    fails<NoBooster>([&] { booster.use(hint, board); });
}
void testUndoBooster(const Board& original) {
    Board board = original;
    UndoBooster booster; Wallet wallet; MoveHistory history;
    booster.buy(wallet);
    history.remember(board); history.remember(board);
    booster.use(history, board); booster.use(history, board);
    fails<NoBooster>([&] { booster.use(history, board); });
}
void testLevel(const Board& board) {
    Level level;
    fails<LevelLocked>([&] { level.advance(); });
    level.check(board);
}
void testDailyReward() {
    DailyReward reward; Wallet wallet;
    reward.claim(1, wallet); reward.claim(2, wallet);
    reward.expire(5);
    fails<AlreadyClaimed>([&] { reward.claim(2, wallet); });
}
void testAchievement(const Board& board) {
    Achievement achievement; Wallet wallet;
    fails<RewardUnavailable>([&] { achievement.claim(wallet); });
    achievement.evaluate(board);
}
void testPlayerProfile(const Board& board) {
    PlayerProfile profile;
    profile.rename("Alex");
    fails<InvalidName>([&] { profile.rename(""); });
    profile.finish(board);
}
void testLeaderboard(const Board& board) {
    Leaderboard leaderboard;
    for (int i = 0; i < 6; ++i) leaderboard.submit(board);
    CHECK(leaderboard.rank(board.points()) == 1);
}
void testSession() {
    Session session; HintFinder hint; Board initial(42);
    PlayerProfile profile;
    hint.find(initial); session.play(hint.path());
    session.close(profile);
    fails<SessionClosed>([&] { session.close(profile); });
    fails<SessionClosed>([&] { session.play(hint.path()); });
}
void testMoveBudget(const Board& board) {
    MoveBudget budget;
    for (int i = 0; i < 20; ++i) budget.consume();
    fails<MoveLimit>([&] { budget.consume(); });
    budget.reward(board);
}
void testCombo() {
    Combo combo; Wallet wallet;
    combo.update(2);
    for (int i = 0; i < 3; ++i) combo.update(16);
    combo.reward(wallet); combo.reward(wallet);
}
void testTileStatistics(const Board& board) {
    TileStatistics statistics;
    CHECK(statistics.mean() == 0);
    statistics.scan(board);
    CHECK(statistics.mean() > 0);
}
void testScoreGoal(const Board& board) {
    ScoreGoal goal; Wallet wallet;
    goal.update(board);
    fails<RewardUnavailable>([&] { goal.redeem(wallet); });
}
void testMoveGoal(const Board& board) {
    MoveGoal goal; Wallet wallet;
    goal.update(board);
    fails<RewardUnavailable>([&] { goal.redeem(wallet); });
}
void testTileGoal(const Board& board) {
    TileGoal goal; Wallet wallet;
    goal.inspect(board);
    fails<RewardUnavailable>([&] { goal.redeem(wallet); });
}
void testShop() {
    Shop shop; Wallet wallet; HintBooster hint; UndoBooster undo;
    shop.sellHint(hint, wallet);
    shop.sellUndo(undo, wallet);
}
void testGameClock() {
    GameClock clock;
    clock.tick(10); clock.pause(true); clock.tick(5);
    fails<InvalidAmount>([&] { clock.tick(-1); });
}
void testTimedChallenge(const Board& board) {
    TimedChallenge challenge;
    challenge.tick(2); challenge.finish(board);
    challenge.tick(3);
}
void testEnergy() {
    Energy energy;
    for (int i = 0; i < 5; ++i) energy.spend();
    fails<MoveLimit>([&] { energy.spend(); });
    energy.refill(2);
    fails<InvalidAmount>([&] { energy.refill(0); });
}
void testEnergyShop() {
    EnergyShop shop; Energy energy; Wallet wallet;
    shop.purchase(energy, wallet); shop.discount(2);
    fails<InvalidAmount>([&] { shop.discount(99); });
}
void testTutorial(const Board& board) {
    Tutorial tutorial;
    tutorial.observe(board); tutorial.skip();
    tutorial.observe(board);
}
void testGameSettings() {
    GameSettings settings;
    settings.mute(); settings.adjustVolume(80);
    fails<InvalidAmount>([&] { settings.adjustVolume(101); });
}
void testDifficulty(const Board& board) {
    Difficulty difficulty;
    difficulty.increase();
    difficulty.qualifies(board);
}
void testBoardSnapshot(const Board& original) {
    Board board = original;
    BoardSnapshot snapshot;
    fails<NoUndo>([&] { snapshot.restore(board); });
    snapshot.capture(board); snapshot.restore(board);
}
void testReplay() {
    Replay replay; HintFinder hint; Board initial(42);
    hint.find(initial); replay.record(hint.path());
    CHECK(replay.reproduce().moveCount() == 1);
    fails<InvalidAmount>([&] { replay.record({}); });
}
void testChainStatistics() {
    ChainStatistics statistics;
    CHECK(statistics.average() == 0);
    statistics.record({ {0, 0}, {0, 1} });
    CHECK(statistics.average() == 2);
}
void testCoinReward() {
    CoinReward reward; Wallet wallet;
    reward.award(2, wallet); reward.award(32, wallet);
    reward.increaseCap(2);
    fails<InvalidAmount>([&] { reward.increaseCap(0); });
}
void testLoginStreak() {
    LoginStreak streak; Wallet wallet;
    for (int i = 0; i < 7; ++i) streak.visit(i);
    streak.visit(6);
    streak.bonus(wallet); streak.bonus(wallet);
}
void testTournament(const Board& board) {
    Tournament tournament; Wallet wallet;
    for (int i = 0; i < 3; ++i) tournament.enter(board);
    tournament.payout(board.points(), wallet);
    fails<SessionClosed>([&] { tournament.enter(board); });
}
void testPersonalBest(const Board& board) {
    PersonalBest best;
    best.efficiency();
    best.update(board); best.update(board);
    best.efficiency();
}
void testPracticeMode() {
    PracticeMode practice; HintFinder hint; Board initial(42);
    hint.find(initial);
    practice.tryMove(hint.path()); practice.restart();
}
void testChallengeTicket() {
    ChallengeTicket ticket; Wallet wallet;
    fails<NoBooster>([&] { ticket.redeem(); });
    ticket.purchase(wallet); ticket.redeem();
}
void testDailyChallenge(const Board& board) {
    DailyChallenge challenge;
    fails<SessionClosed>([&] { challenge.submit(board); });
    challenge.open(1); challenge.submit(board);
    fails<AlreadyClaimed>([&] { challenge.open(1); });
}
void testRewardBundle() {
    RewardBundle bundle; Wallet wallet;
    bundle.upgrade(5); bundle.open(wallet);
    fails<AlreadyClaimed>([&] { bundle.open(wallet); });
    fails<InvalidAmount>([&] { bundle.upgrade(2); });
}
void testSeason(const Board& board) {
    Season season;
    season.submit(board); season.renew();
}
void testProgressReport(const Board& board) {
    ProgressReport report;
    report.collect(board);
    CHECK(report.combinedAverage() > 0);
}
void testPuzzleAccount(const Board& board) {
    PuzzleAccount account;
    account.start(); account.finish(board);
}
void testBoosterPack(const Board& board) {
    BoosterPack pack; Wallet wallet; HintFinder hint;
    pack.purchase(wallet); pack.hint(hint, board);
    wallet.pay(wallet.balance());
    fails<InsufficientCoins>([&] { pack.purchase(wallet); });
}
void testMoveReview() {
    MoveReview review; Wallet wallet;
    review.record({ {0, 0}, {0, 1} }, 16);
    review.reward(wallet);
}
void testGameMode(const Board& board) {
    GameMode mode;
    mode.accept(board); mode.nextRound();
}
void testTrainingPlan() {
    TrainingPlan training; HintFinder hint; Board initial(42);
    hint.find(initial);
    training.exercise(hint.path()); training.restart();
}
void testRewardCenter() {
    RewardCenter center; Wallet wallet;
    center.login(1, wallet); center.merged(32, wallet);
}
void testChallengeHub(const Board& board) {
    ChallengeHub hub;
    hub.dailyEntry(1, board); hub.tournamentEntry(board);
}
void testPuzzleArchive(const Board& original) {
    Board board = original;
    PuzzleArchive archive;
    archive.save(board); archive.load(board);
}
void testGameStatistics(const Board& board) {
    GameStatistics statistics;
    statistics.finish(board);
    statistics.move({ {0, 0}, {0, 1} }, 4);
}
void testPuzzleGame(const Board& board) {
    PuzzleGame game;
    game.finish(board);
    game.move({ {0, 0}, {0, 1} }, 4);
}

void testBoard() {
    Board board(42);
    CHECK(board.hasMove());
    CHECK(board.size() == 5);
    fails<std::out_of_range>([&] { board.at({ -1, 0 }); });
    fails<std::invalid_argument>([&] { board.merge({ {0, 0} }); });
    fails<std::invalid_argument>([&] { board.merge({ {0, 0}, {0, 0} }); });

    HintFinder hint;
    CHECK(hint.find(board));
    auto path = hint.path();
    Number value = board.at(path.front());

    CHECK(board.merge(path) == value * 2);
    CHECK(board.moveCount() == 1);
    CHECK(board.points() == value * 2);

    for (int i = 0; i < 25; ++i) {
        for (int j = 0; j < 25; ++j) {
            Cell a{ i / 5, i % 5 }, b{ j / 5, j % 5 };
            if (board.at(a) > board.at(b)) {
                fails<InvalidChain>([&] { board.merge({ a, b }); });
                return;
            }
        }
    }
}

int main() {
    try {
        testBoard();
        Board board(42);
        HintFinder hint;
        CHECK(hint.find(board));
        board.merge(hint.path());

        testWallet(); testScoreRecord(board);
        testMoveHistory(board); testHintFinder(board);
        testHintBooster(board); testUndoBooster(board);
        testLevel(board); testDailyReward();
        testAchievement(board); testPlayerProfile(board);
        testLeaderboard(board); testSession();
        testMoveBudget(board); testCombo();
        testTileStatistics(board); testScoreGoal(board);
        testMoveGoal(board); testTileGoal(board);
        testShop(); testGameClock();
        testTimedChallenge(board); testEnergy();
        testEnergyShop(); testTutorial(board);
        testGameSettings(); testDifficulty(board);
        testBoardSnapshot(board); testReplay();
        testChainStatistics(); testCoinReward();
        testLoginStreak(); testTournament(board);
        testPersonalBest(board); testPracticeMode();
        testChallengeTicket(); testDailyChallenge(board);
        testRewardBundle(); testSeason(board);
        testProgressReport(board); testPuzzleAccount(board);
        testBoosterPack(board); testMoveReview();
        testGameMode(board); testTrainingPlan();
        testRewardCenter(); testChallengeHub(board);
        testPuzzleArchive(board); testGameStatistics(board);
        testPuzzleGame(board);

        std::cout << "Tests passed\n";
        return 0;
    }
    catch (...) {
        return 1;
    }
}
