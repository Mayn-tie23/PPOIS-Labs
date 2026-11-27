# 2248 — Number Merge Puzzle

C++17 console puzzle inspired by 2248. Connect adjacent tiles; first two must match, subsequent tiles may match or double. Merge rounds up to a power of two. Selected cells refill directly (no gravity).

## Build and run

```sh
cmake -S lab3 -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Run `build/puzzle` (Windows: `build/Debug/puzzle.exe`). Enter row/column pairs, h for hint, u for undo, q to quit.

## Class inventory

Class | Fields | Behaviors | Related classes
---|---:|---:|---
Wallet | 3 | 2 | 
ScoreRecord | 3 | 2 | Board
MoveHistory | 3 | 2 | Board
HintFinder | 3 | 2 | Board, Cell
HintBooster | 3 | 2 | Board, Wallet, HintFinder
UndoBooster | 3 | 2 | Board, Wallet, MoveHistory
Level | 3 | 2 | Board
DailyReward | 3 | 2 | Wallet
Achievement | 3 | 2 | Board, Wallet
PlayerProfile | 3 | 2 | Board, ScoreRecord
Leaderboard | 3 | 2 | Board
Session | 3 | 2 | Board, Cell, MoveHistory, PlayerProfile
MoveBudget | 3 | 2 | Board
Combo | 3 | 2 | Wallet
TileStatistics | 3 | 2 | Board
ScoreGoal | 3 | 2 | Board, Wallet
MoveGoal | 3 | 2 | Board, Wallet
TileGoal | 3 | 2 | Board, Wallet
Shop | 3 | 2 | Wallet, HintBooster, UndoBooster
GameClock | 3 | 2 | 
TimedChallenge | 3 | 2 | Board, GameClock
Energy | 3 | 2 | 
EnergyShop | 3 | 2 | Wallet, Energy
Tutorial | 3 | 2 | Board
GameSettings | 3 | 2 | 
Difficulty | 3 | 2 | Board
BoardSnapshot | 3 | 2 | Board
Replay | 3 | 2 | Board, Cell
ChainStatistics | 3 | 2 | Cell
CoinReward | 3 | 2 | Wallet
LoginStreak | 3 | 2 | Wallet
Tournament | 3 | 2 | Board, Wallet, Leaderboard
PersonalBest | 3 | 2 | Board
PracticeMode | 3 | 2 | Board, Cell
ChallengeTicket | 3 | 2 | Wallet
DailyChallenge | 3 | 2 | Board, ScoreGoal
RewardBundle | 3 | 2 | Wallet
Season | 3 | 2 | Board, Leaderboard
ProgressReport | 3 | 2 | Board, ScoreRecord, TileStatistics
PuzzleAccount | 3 | 2 | Board, Wallet, PlayerProfile, Energy
BoosterPack | 3 | 2 | Board, Wallet, HintFinder, HintBooster, UndoBooster
MoveReview | 3 | 2 | Cell, Wallet, Combo, ChainStatistics
GameMode | 3 | 2 | Board, MoveBudget, Difficulty
TrainingPlan | 3 | 2 | Cell, Tutorial, PracticeMode
RewardCenter | 3 | 2 | Wallet, DailyReward, CoinReward
ChallengeHub | 3 | 2 | Board, Tournament, DailyChallenge
PuzzleArchive | 3 | 2 | Board, BoardSnapshot, Replay
GameStatistics | 3 | 2 | Board, Cell, ScoreRecord, PersonalBest, MoveReview
PuzzleGame | 3 | 2 | Board, Cell, PuzzleAccount, RewardCenter, GameStatistics
Board | 4 | 3 | Cell
Cell | 2 | 0 | —

## Details

### Wallet
Fields: `int coins=100; int earned=0; int spent=0;`

Operations: `void credit(int amount)`; `void pay(int amount)`.

### ScoreRecord
Fields: `Number best=0; Number total=0; int games=0;`

Operations: `void record(const Board& board)`; `Number average() const`.

### MoveHistory
Fields: `std::vector<Board> snapshots; int capacity=5; int discarded=0;`

Operations: `void remember(const Board& board)`; `void undo(Board& board)`.

### HintFinder
Fields: `Cell first{0,0}; Cell second{0,0}; int searches=0;`

Operations: `bool find(const Board& board)`; `std::vector<Cell> path() const`.

### HintBooster
Fields: `int stock=2; int price=10; int used=0;`

Operations: `void buy(Wallet& wallet)`; `void use(HintFinder& hint,const Board& board)`.

### UndoBooster
Fields: `int stock=1; int price=20; int used=0;`

Operations: `void buy(Wallet& wallet)`; `void use(MoveHistory& history,Board& board)`.

### Level
Fields: `int number=1; Number target=32; bool completed=false;`

Operations: `bool check(const Board& board)`; `void advance()`.

### DailyReward
Fields: `int lastDay=-1; int streak=0; int base=5;`

Operations: `void claim(int day,Wallet& wallet)`; `void expire(int day)`.

### Achievement
Fields: `Number target=16; bool unlocked=false; bool claimed=false;`

Operations: `void evaluate(const Board& board)`; `void claim(Wallet& wallet)`.

### PlayerProfile
Fields: `std::string name="Player"; int sessions=0; ScoreRecord scores;`

Operations: `void rename(const std::string& value)`; `void finish(const Board& board)`.

### Leaderboard
Fields: `std::vector<Number> scores; int capacity=5; int submissions=0;`

Operations: `void submit(const Board& board)`; `int rank(Number score) const`.

### Session
Fields: `Board current{42}; MoveHistory history; bool active=true;`

Operations: `Number play(const std::vector<Cell>& path)`; `void close(PlayerProfile& profile)`.

### MoveBudget
Fields: `int remaining=20; int bonus=3; int used=0;`

Operations: `void consume()`; `void reward(const Board& board)`.

### Combo
Fields: `int streak=0; int longest=0; Number threshold=16;`

Operations: `void update(Number merged)`; `void reward(Wallet& wallet)`.

### TileStatistics
Fields: `Number largest=0; Number sum=0; int count=0;`

Operations: `void scan(const Board& board)`; `double mean() const`.

### ScoreGoal
Fields: `Number target=64; Number progress=0; bool rewarded=false;`

Operations: `void update(const Board& board)`; `void redeem(Wallet& wallet)`.

### MoveGoal
Fields: `int target=5; int progress=0; bool paid=false;`

Operations: `void update(const Board& board)`; `void redeem(Wallet& wallet)`.

### TileGoal
Fields: `Number target=32; bool reached=false; bool paid=false;`

Operations: `void inspect(const Board& board)`; `void redeem(Wallet& wallet)`.

### Shop
Fields: `int purchases=0; int hintPrice=10; int undoPrice=20;`

Operations: `void sellHint(HintBooster& booster,Wallet& wallet)`; `void sellUndo(UndoBooster& booster,Wallet& wallet)`.

### GameClock
Fields: `int seconds=0; int limit=120; bool paused=false;`

Operations: `void tick(int elapsed)`; `void pause(bool value)`.

### TimedChallenge
Fields: `GameClock clock; Number target=64; bool finished=false;`

Operations: `void tick(int seconds)`; `bool finish(const Board& board)`.

### Energy
Fields: `int current=5; int maximum=5; int spent=0;`

Operations: `void spend()`; `void refill(int amount)`.

### EnergyShop
Fields: `int price=15; int quantity=2; int sales=0;`

Operations: `void purchase(Energy& energy,Wallet& wallet)`; `void discount(int amount)`.

### Tutorial
Fields: `int step=0; int total=3; bool skipped=false;`

Operations: `void observe(const Board& board)`; `void skip()`.

### GameSettings
Fields: `bool sound=true; bool vibration=true; int volume=50;`

Operations: `void mute()`; `void adjustVolume(int value)`.

### Difficulty
Fields: `int tier=1; Number target=32; int moveLimit=20;`

Operations: `void increase()`; `bool qualifies(const Board& board) const`.

### BoardSnapshot
Fields: `Board saved{42}; bool available=false; int restores=0;`

Operations: `void capture(const Board& board)`; `void restore(Board& board)`.

### Replay
Fields: `std::vector<std::vector<Cell>> paths; unsigned seed=42; int runs=0;`

Operations: `void record(const std::vector<Cell>& path)`; `Board reproduce()`.

### ChainStatistics
Fields: `int longest=0; int total=0; int chains=0;`

Operations: `void record(const std::vector<Cell>& path)`; `double average() const`.

### CoinReward
Fields: `int rate=8; int cap=20; int issued=0;`

Operations: `void award(Number merged,Wallet& wallet)`; `void increaseCap(int amount)`.

### LoginStreak
Fields: `int last=-1; int days=0; int longest=0;`

Operations: `void visit(int day)`; `void bonus(Wallet& wallet)`.

### Tournament
Fields: `Leaderboard ranking; int entries=0; int capacity=3;`

Operations: `void enter(const Board& board)`; `void payout(Number score,Wallet& wallet)`.

### PersonalBest
Fields: `Number score=0; int moves=0; int improvements=0;`

Operations: `bool update(const Board& board)`; `double efficiency() const`.

### PracticeMode
Fields: `Board board{42}; int attempts=0; int resets=0;`

Operations: `Number tryMove(const std::vector<Cell>& path)`; `void restart()`.

### ChallengeTicket
Fields: `int price=5; int tickets=0; int used=0;`

Operations: `void purchase(Wallet& wallet)`; `void redeem()`.

### DailyChallenge
Fields: `ScoreGoal goal; int day=-1; bool active=false;`

Operations: `void open(int value)`; `void submit(const Board& board)`.

### RewardBundle
Fields: `int coins=10; bool opened=false; int opens=0;`

Operations: `void open(Wallet& wallet)`; `void upgrade(int amount)`.

### Season
Fields: `int number=1; int games=0; Leaderboard leaderboard;`

Operations: `void submit(const Board& board)`; `void renew()`.

### ProgressReport
Fields: `ScoreRecord scores; TileStatistics tiles; int reports=0;`

Operations: `void collect(const Board& board)`; `double combinedAverage() const`.

### PuzzleAccount
Fields: `PlayerProfile profile; Wallet wallet; Energy energy;`

Operations: `void start()`; `void finish(const Board& board)`.

### BoosterPack
Fields: `HintBooster hints; UndoBooster undos; int packs=0;`

Operations: `void purchase(Wallet& wallet)`; `void hint(HintFinder& finder,const Board& board)`.

### MoveReview
Fields: `ChainStatistics chains; Combo combo; int reviews=0;`

Operations: `void record(const std::vector<Cell>& path,Number result)`; `void reward(Wallet& wallet)`.

### GameMode
Fields: `Difficulty difficulty; MoveBudget budget; int completed=0;`

Operations: `void accept(const Board& board)`; `void nextRound()`.

### TrainingPlan
Fields: `Tutorial tutorial; PracticeMode practice; int lessons=0;`

Operations: `void exercise(const std::vector<Cell>& path)`; `void restart()`.

### RewardCenter
Fields: `DailyReward daily; CoinReward mergeReward; int claims=0;`

Operations: `void login(int day,Wallet& wallet)`; `void merged(Number value,Wallet& wallet)`.

### ChallengeHub
Fields: `DailyChallenge daily; Tournament tournament; int submissions=0;`

Operations: `void dailyEntry(int day,const Board& board)`; `void tournamentEntry(const Board& board)`.

### PuzzleArchive
Fields: `BoardSnapshot snapshot; Replay replay; int saves=0;`

Operations: `void save(const Board& board)`; `void load(Board& board)`.

### GameStatistics
Fields: `PersonalBest best; MoveReview review; ScoreRecord scores;`

Operations: `void finish(const Board& board)`; `void move(const std::vector<Cell>& path,Number value)`.

### PuzzleGame
Fields: `PuzzleAccount account; RewardCenter rewards; GameStatistics statistics;`

Operations: `void finish(const Board& board)`; `void move(const std::vector<Cell>& path,Number value)`.

### Board
Fields: tiles, random, score, moves. Operations: adjacent, merge, hasMove. Cell stores row and column.

## Exceptions

InvalidAmount, InsufficientCoins, NoUndo, NoHint, NoBooster, LevelLocked, AlreadyClaimed, RewardUnavailable, InvalidName, SessionClosed, MoveLimit, InvalidChain

## Counts
Domain types: 51 (including Cell); fields: 153; candidate behaviors: 101; associations: 99; custom exceptions: 12. Counts include supporting systems; not all are exposed by the CLI.

## Local verification
GCC/CMake build and CTest passed. Domain implementation line coverage: 440/459 (95.86%) as measured by gcov; CLI and headers are not included. GitHub workflow, Windows release and plagiarism check are not verified. Some supporting classes have limited integration and several operations are simple state changes; the instructor may count fewer than the 101 candidate behaviors. Default values and some long methods remain.
