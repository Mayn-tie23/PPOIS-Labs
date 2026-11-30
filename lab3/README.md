\# Lab 3 — 2248 Number Merge Puzzle



C++17 object-oriented puzzle game based on connecting and merging adjacent numbered tiles.



\## Class inventory



| Class | Fields | Methods | Associations |

|---|---:|---|---|

| Achievement | 3 | evaluate, claim | Board, Wallet |

| Board | 4 | adjacent, merge, hasMove | Cell |

| BoardSnapshot | 3 | capture, restore | Board |

| BoosterPack | 3 | purchase, hint | Board, Wallet, HintFinder, HintBooster, UndoBooster |

| Cell | 2 | — | — |

| ChainStatistics | 3 | record, average | Cell |

| ChallengeHub | 3 | dailyEntry, tournamentEntry | Board, Tournament, DailyChallenge |

| ChallengeTicket | 3 | purchase, redeem | Wallet |

| CoinReward | 3 | award, increaseCap | Wallet |

| Combo | 3 | update, reward | Wallet |

| DailyChallenge | 3 | open, submit | Board, ScoreGoal |

| DailyReward | 3 | claim, expire | Wallet |

| Difficulty | 3 | increase, qualifies | Board |

| Energy | 3 | spend, refill | — |

| EnergyShop | 3 | purchase, discount | Wallet, Energy |

| GameClock | 3 | tick, pause | — |

| GameMode | 3 | accept, nextRound | Board, MoveBudget, Difficulty |

| GameSettings | 3 | mute, adjustVolume | — |

| GameStatistics | 3 | finish, move | Board, Cell, ScoreRecord, PersonalBest, MoveReview |

| HintBooster | 3 | buy, use | Board, Wallet, HintFinder |

| HintFinder | 3 | find, path | Board, Cell |

| Leaderboard | 3 | submit, rank | Board |

| Level | 3 | check, advance | Board |

| LoginStreak | 3 | visit, bonus | Wallet |

| MoveBudget | 3 | consume, reward | Board |

| MoveGoal | 3 | update, redeem | Board, Wallet |

| MoveHistory | 3 | remember, undo | Board |

| MoveReview | 3 | record, reward | Cell, Wallet, Combo, ChainStatistics |

| PersonalBest | 3 | update, efficiency | Board |

| PlayerProfile | 3 | rename, finish | Board, ScoreRecord |

| PracticeMode | 3 | tryMove, restart | Board, Cell |

| ProgressReport | 3 | collect, combinedAverage | Board, ScoreRecord, TileStatistics |

| PuzzleAccount | 3 | start, finish | Board, Wallet, PlayerProfile, Energy |

| PuzzleArchive | 3 | save, load | Board, BoardSnapshot, Replay |

| PuzzleGame | 3 | finish, move | Board, Cell, PuzzleAccount, RewardCenter, GameStatistics |

| Replay | 3 | record, reproduce | Board, Cell |

| RewardBundle | 3 | open, upgrade | Wallet |

| RewardCenter | 3 | login, merged | Wallet, DailyReward, CoinReward |

| ScoreGoal | 3 | update, redeem | Board, Wallet |

| ScoreRecord | 3 | record, average | Board |

| Season | 3 | submit, renew | Board, Leaderboard |

| Session | 3 | play, close | Board, Cell, MoveHistory, PlayerProfile |

| Shop | 3 | sellHint, sellUndo | Wallet, HintBooster, UndoBooster |

| TileGoal | 3 | inspect, redeem | Board, Wallet |

| TileStatistics | 3 | scan, mean | Board |

| TimedChallenge | 3 | tick, finish | Board, GameClock |

| Tournament | 3 | enter, payout | Board, Wallet, Leaderboard |

| TrainingPlan | 3 | exercise, restart | Cell, Tutorial, PracticeMode |

| Tutorial | 3 | observe, skip | Board |

| UndoBooster | 3 | buy, use | Board, Wallet, MoveHistory |

| Wallet | 3 | credit, pay | — |



\## Exceptions (12)



\- InvalidAmount

\- InsufficientCoins

\- NoUndo

\- NoHint

\- NoBooster

\- LevelLocked

\- AlreadyClaimed

\- RewardUnavailable

\- InvalidName

\- SessionClosed

\- MoveLimit

\- InvalidChain



\## Summary statistics



| Metric | Value |

|---|---:|

| Domain types including Cell | 51 |

| Fields | 153 |

| Candidate behaviors | 101 |

| Associations | 99 |

| Exceptions | 12 |



\## Build and test



```powershell

cmake -S lab3 -B lab3/build

cmake --build lab3/build --config Release

ctest --test-dir lab3/build -C Release --output-on-failure

```



\## Verification



\- Unit tests: Passed

\- Cppcheck: Passed

\- GitHub Actions: Passed

\- Previously measured domain coverage: 95.86%



