#include "Game.h"
#include <iostream>
#define CHECK(x) do { if(!(x)) throw std::runtime_error(#x); } while(false)
template<class E,class F> void fails(F f) { try { f(); } catch(const E&) { return; } throw std::runtime_error("Expected exception"); }
void testWallet(Board board) { Wallet x; x.credit(20); x.pay(10); CHECK(x.balance()==110); fails<InvalidAmount>([&]{x.credit(0);}); fails<InvalidAmount>([&]{x.pay(0);}); fails<InsufficientCoins>([&]{x.pay(999);}); }
void testScoreRecord(Board board) { ScoreRecord x; CHECK(x.average()==0); x.record(board); CHECK(x.average()==board.points()); }
void testMoveHistory(Board board) { MoveHistory x; fails<NoUndo>([&]{x.undo(board);}); for(int i=0;i<6;++i)x.remember(board); x.undo(board); }
void testHintFinder(Board board) { HintFinder x; fails<NoHint>([&]{x.path();}); CHECK(x.find(board)); CHECK(x.path().size()==2); }
void testHintBooster(Board board) { HintBooster x; Wallet w; HintFinder h; x.buy(w); for(int i=0;i<3;++i)x.use(h,board); fails<NoBooster>([&]{x.use(h,board);}); }
void testUndoBooster(Board board) { UndoBooster x; Wallet w; MoveHistory h; x.buy(w); h.remember(board); h.remember(board); x.use(h,board); x.use(h,board); fails<NoBooster>([&]{x.use(h,board);}); }
void testLevel(Board board) { Level x; fails<LevelLocked>([&]{x.advance();}); x.check(board); }
void testDailyReward(Board board) { DailyReward x; Wallet w; x.claim(1,w); x.claim(2,w); x.expire(5); fails<AlreadyClaimed>([&]{x.claim(2,w);}); }
void testAchievement(Board board) { Achievement x; Wallet w; fails<RewardUnavailable>([&]{x.claim(w);}); x.evaluate(board); }
void testPlayerProfile(Board board) { PlayerProfile x; x.rename("Alex"); fails<InvalidName>([&]{x.rename("");}); x.finish(board); }
void testLeaderboard(Board board) { Leaderboard x; for(int i=0;i<6;++i)x.submit(board); CHECK(x.rank(board.points())==1); }
void testSession(Board board) { Session x; HintFinder h; Board initial(42); h.find(initial); x.play(h.path()); PlayerProfile profile; x.close(profile); fails<SessionClosed>([&]{x.close(profile);}); fails<SessionClosed>([&]{x.play(h.path());}); }
void testMoveBudget(Board board) { MoveBudget x; for(int i=0;i<20;++i)x.consume(); fails<MoveLimit>([&]{x.consume();}); x.reward(board); }
void testCombo(Board board) { Combo x; Wallet w; x.update(2); for(int i=0;i<3;++i)x.update(16); x.reward(w); x.reward(w); }
void testTileStatistics(Board board) { TileStatistics x; CHECK(x.mean()==0); x.scan(board); CHECK(x.mean()>0); }
void testScoreGoal(Board board) { ScoreGoal x; Wallet w; x.update(board); fails<RewardUnavailable>([&]{x.redeem(w);}); }
void testMoveGoal(Board board) { MoveGoal x; Wallet w; x.update(board); fails<RewardUnavailable>([&]{x.redeem(w);}); }
void testTileGoal(Board board) { TileGoal x; Wallet w; x.inspect(board); fails<RewardUnavailable>([&]{x.redeem(w);}); }
void testShop(Board board) { Shop x; Wallet w; HintBooster h; UndoBooster u; x.sellHint(h,w); x.sellUndo(u,w); }
void testGameClock(Board board) { GameClock x; x.tick(10); x.pause(true); x.tick(5); fails<InvalidAmount>([&]{x.tick(-1);}); }
void testTimedChallenge(Board board) { TimedChallenge x; x.tick(2); x.finish(board); x.tick(3); }
void testEnergy(Board board) { Energy x; for(int i=0;i<5;++i)x.spend(); fails<MoveLimit>([&]{x.spend();}); x.refill(2); fails<InvalidAmount>([&]{x.refill(0);}); }
void testEnergyShop(Board board) { EnergyShop x; Energy e; Wallet w; x.purchase(e,w); x.discount(2); fails<InvalidAmount>([&]{x.discount(99);}); }
void testTutorial(Board board) { Tutorial x; x.observe(board); x.skip(); x.observe(board); }
void testGameSettings(Board board) { GameSettings x; x.mute(); x.adjustVolume(80); fails<InvalidAmount>([&]{x.adjustVolume(101);}); }
void testDifficulty(Board board) { Difficulty x; x.increase(); x.qualifies(board); }
void testBoardSnapshot(Board board) { BoardSnapshot x; fails<NoUndo>([&]{x.restore(board);}); x.capture(board); x.restore(board); }
void testReplay(Board board) { Replay x; HintFinder h; Board initial(42); h.find(initial); x.record(h.path()); CHECK(x.reproduce().moveCount()==1); fails<InvalidAmount>([&]{x.record({});}); }
void testChainStatistics(Board board) { ChainStatistics x; CHECK(x.average()==0); x.record({{0,0},{0,1}}); CHECK(x.average()==2); }
void testCoinReward(Board board) { CoinReward x; Wallet w; x.award(2,w); x.award(32,w); x.increaseCap(2); fails<InvalidAmount>([&]{x.increaseCap(0);}); }
void testLoginStreak(Board board) { LoginStreak x; Wallet w; for(int i=0;i<7;++i)x.visit(i); x.visit(6); x.bonus(w); x.bonus(w); }
void testTournament(Board board) { Tournament x; Wallet w; for(int i=0;i<3;++i)x.enter(board); x.payout(board.points(),w); fails<SessionClosed>([&]{x.enter(board);}); }
void testPersonalBest(Board board) { PersonalBest x; x.efficiency(); x.update(board); x.update(board); x.efficiency(); }
void testPracticeMode(Board board) { PracticeMode x; HintFinder h; Board initial(42); h.find(initial); x.tryMove(h.path()); x.restart(); }
void testChallengeTicket(Board board) { ChallengeTicket x; Wallet w; fails<NoBooster>([&]{x.redeem();}); x.purchase(w); x.redeem(); }
void testDailyChallenge(Board board) { DailyChallenge x; fails<SessionClosed>([&]{x.submit(board);}); x.open(1); x.submit(board); fails<AlreadyClaimed>([&]{x.open(1);}); }
void testRewardBundle(Board board) { RewardBundle x; Wallet w; x.upgrade(5); x.open(w); fails<AlreadyClaimed>([&]{x.open(w);}); fails<InvalidAmount>([&]{x.upgrade(2);}); }
void testSeason(Board board) { Season x; x.submit(board); x.renew(); }
void testProgressReport(Board board) { ProgressReport x; x.collect(board); CHECK(x.combinedAverage()>0); }
void testPuzzleAccount(Board board) { PuzzleAccount x; x.start(); x.finish(board); }
void testBoosterPack(Board board) { BoosterPack x; Wallet w; HintFinder h; x.purchase(w); x.hint(h,board); w.pay(w.balance()); fails<InsufficientCoins>([&]{x.purchase(w);}); }
void testMoveReview(Board board) { MoveReview x; Wallet w; x.record({{0,0},{0,1}},16); x.reward(w); }
void testGameMode(Board board) { GameMode x; x.accept(board); x.nextRound(); }
void testTrainingPlan(Board board) { TrainingPlan x; HintFinder h; Board initial(42); h.find(initial); x.exercise(h.path()); x.restart(); }
void testRewardCenter(Board board) { RewardCenter x; Wallet w; x.login(1,w); x.merged(32,w); }
void testChallengeHub(Board board) { ChallengeHub x; x.dailyEntry(1,board); x.tournamentEntry(board); }
void testPuzzleArchive(Board board) { PuzzleArchive x; x.save(board); x.load(board); }
void testGameStatistics(Board board) { GameStatistics x; x.finish(board); x.move({{0,0},{0,1}},4); }
void testPuzzleGame(Board board) { PuzzleGame x; x.finish(board); x.move({{0,0},{0,1}},4); }
void testBoard() {
    Board board(42);
    CHECK(board.hasMove());
    CHECK(board.size()==5);
    fails<std::out_of_range>([&]{board.at({-1,0});});
    fails<std::invalid_argument>([&]{board.merge({{0,0}});});
    fails<std::invalid_argument>([&]{board.merge({{0,0},{0,0}});});
    HintFinder hint;
    CHECK(hint.find(board));
    auto path=hint.path();
    Number value=board.at(path.front());
    CHECK(board.merge(path)==value*2);
    CHECK(board.moveCount()==1);
    CHECK(board.points()==value*2);
    for(int i=0;i<25;++i) for(int j=0;j<25;++j) {
        Cell a{i/5,i%5}, b{j/5,j%5};
        if(board.at(a)>board.at(b)) {
            fails<InvalidChain>([&]{board.merge({a,b});});
            return;
        }
    }
}
int main() { testBoard(); Board board(42); HintFinder hint; CHECK(hint.find(board)); board.merge(hint.path());
 testWallet(board);
 testScoreRecord(board);
 testMoveHistory(board);
 testHintFinder(board);
 testHintBooster(board);
 testUndoBooster(board);
 testLevel(board);
 testDailyReward(board);
 testAchievement(board);
 testPlayerProfile(board);
 testLeaderboard(board);
 testSession(board);
 testMoveBudget(board);
 testCombo(board);
 testTileStatistics(board);
 testScoreGoal(board);
 testMoveGoal(board);
 testTileGoal(board);
 testShop(board);
 testGameClock(board);
 testTimedChallenge(board);
 testEnergy(board);
 testEnergyShop(board);
 testTutorial(board);
 testGameSettings(board);
 testDifficulty(board);
 testBoardSnapshot(board);
 testReplay(board);
 testChainStatistics(board);
 testCoinReward(board);
 testLoginStreak(board);
 testTournament(board);
 testPersonalBest(board);
 testPracticeMode(board);
 testChallengeTicket(board);
 testDailyChallenge(board);
 testRewardBundle(board);
 testSeason(board);
 testProgressReport(board);
 testPuzzleAccount(board);
 testBoosterPack(board);
 testMoveReview(board);
 testGameMode(board);
 testTrainingPlan(board);
 testRewardCenter(board);
 testChallengeHub(board);
 testPuzzleArchive(board);
 testGameStatistics(board);
 testPuzzleGame(board);
 std::cout << "Tests passed\n"; }
