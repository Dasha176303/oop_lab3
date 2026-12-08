#ifndef LAB3_GAME_H_
#define LAB3_GAME_H_
#include <utility>
#include <stdexcept>
#include <limits>
#include "command.h"
#include "level.h"
#include "manager.h"
template<class LevelSource>
class Game {
 public:
	Game(LevelSource source, AbilityType first, GameRules rules = GameRules())
			: source_(std::move(source)), level_(source_.Create(0, std::random_device{}(), rules)) {
		level_.get_player().LearnAbility(first);
	}
	Game(LevelSource source, int index, Level level)
			: source_(std::move(source)), index_(index), level_(std::move(level)) {
		if (!source_.HasLevel(index_)) throw std::invalid_argument("invalid saved level index");
	}
	const Level& get_level() const { return level_; }
	int get_index() const { return index_; }
	bool IsOver() const { return finished_; }
	bool ChooseUpgrade(AbilityType type) {
		if (finished_) return false;
		const bool result = level_.get_player().ChooseUpgrade(type, !level_.get_rules().Has(GameRules::kNoUpgrades));
		NormalizeUpgrades();
		return result;
	}
	bool Execute(Command command) {
		if (finished_ || level_.get_player().get_state().pending>0) return false;
		bool turn=false, result=true;
		switch (command.type) {
			case CommandType::kUp: level_.MovePlayer({0,-1}); turn=true; break;
			case CommandType::kDown: level_.MovePlayer({0,1}); turn=true; break;
			case CommandType::kLeft: level_.MovePlayer({-1,0}); turn=true; break;
			case CommandType::kRight: level_.MovePlayer({1,0}); turn=true; break;
			case CommandType::kEndTurn: turn=true; break;
			case CommandType::kArea: result=Use(AbilityType::kArea,command.target); break;
			case CommandType::kRanged: result=Use(AbilityType::kRanged,command.target); break;
			case CommandType::kHeal: result=Use(AbilityType::kHeal,command.target); break;
			case CommandType::kTeleport: result=Use(AbilityType::kTeleport,command.target); break;
			default: return false;
		}
		level_.RemoveDeadRobots(); level_.CheckWin();
		if (turn && level_.get_state()==LevelState::kRunning) { Manager manager(level_); manager.ExecuteTurn(); }
		NormalizeUpgrades();
		if (level_.get_state()==LevelState::kLost) finished_=true;
		if (level_.get_state()==LevelState::kWon) Advance();
		return result;
	}
 private:
	void NormalizeUpgrades() {
		if (level_.get_rules().Has(GameRules::kNoUpgrades)) level_.get_player().SkipUnavailableUpgrades();
	}
	bool Use(AbilityType type,Position target) { return level_.UseAbility(level_.get_player(),type,target); }
	void Advance() {
		if (index_ == std::numeric_limits<int>::max())
			throw std::overflow_error("level index overflow");
		if (!source_.HasLevel(index_ + 1)) { finished_=true; return; }
		Level next = source_.Create(index_ + 1, level_.NextSeed(), level_.get_rules());
		next.ReplacePlayer(level_.get_player());
		level_=std::move(next); ++index_;
	}
	LevelSource source_;
	int index_=0;
	Level level_;
	bool finished_=false;
};
#endif
