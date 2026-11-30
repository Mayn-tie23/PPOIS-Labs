#pragma once
#include <stdexcept>
class InvalidAmount : public std::runtime_error { public: InvalidAmount() : std::runtime_error("InvalidAmount") {} };
class InsufficientCoins : public std::runtime_error { public: InsufficientCoins() : std::runtime_error("InsufficientCoins") {} };
class NoUndo : public std::runtime_error { public: NoUndo() : std::runtime_error("NoUndo") {} };
class NoHint : public std::runtime_error { public: NoHint() : std::runtime_error("NoHint") {} };
class NoBooster : public std::runtime_error { public: NoBooster() : std::runtime_error("NoBooster") {} };
class LevelLocked : public std::runtime_error { public: LevelLocked() : std::runtime_error("LevelLocked") {} };
class AlreadyClaimed : public std::runtime_error { public: AlreadyClaimed() : std::runtime_error("AlreadyClaimed") {} };
class RewardUnavailable : public std::runtime_error { public: RewardUnavailable() : std::runtime_error("RewardUnavailable") {} };
class InvalidName : public std::runtime_error { public: InvalidName() : std::runtime_error("InvalidName") {} };
class SessionClosed : public std::runtime_error { public: SessionClosed() : std::runtime_error("SessionClosed") {} };
class MoveLimit : public std::runtime_error { public: MoveLimit() : std::runtime_error("MoveLimit") {} };
class InvalidChain : public std::runtime_error { public: InvalidChain() : std::runtime_error("InvalidChain") {} };
