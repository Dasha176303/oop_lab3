#ifndef LAB3_LEVEL_H_
#define LAB3_LEVEL_H_
#include <list>
#include <random>
#include <vector>
#include "field.h"
#include "factory.h"
#include "robot.h"
#include "game_rules.h"
class Level {
 public:
	Level(int width, int height, int turn = 0, GameRules rules = GameRules());
	const GameRules& get_rules() const { return rules_; }
	bool get_ability_used() const { return ability_used_; }
	void RestoreAbilityUsed(bool used);
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;
	Level(Level&&) = default;
	Level& operator=(Level&&) = default;
	const Field& get_field() const { return field_; }
	const std::list<Robot>& get_robots() const { return robots_; }
	const std::vector<Factory>& get_factories() const { return factories_; }
	const Robot& get_player() const;
	Robot& get_player();
	int get_turn() const { return turn_; }
	int RandomIndex(int count);
	unsigned int NextSeed() { return random_(); }
	void Seed(unsigned int seed) { random_.seed(seed); }
	LevelState get_state() const { return state_; }
	bool CanOccupy(Position position) const;
	Robot* FindRobotAt(Position position);
	std::vector<Robot*> TargetsAround(const Robot& user, int radius);
	Robot& AddRobot(RobotState state);
	void AddPlayer(Position position);
	void AddEnemy(Position position, int rank = 1, bool from_factory = false);
	void AddFriend(Position position);
	void SetWall(Position position);
	void AddFactory(Position position, int period);
	void RestoreFactory(const Factory& factory);
	void AddCellStatus(Position position, StatusType type);
	void GenerateCellStatuses(int difficulty);
	void ApplyCellStatus(Robot& robot);
	void MovePlayer(Position delta);
	void MoveRobot(Robot& robot, Position destination);
	bool UseAbility(Robot& robot, AbilityType type, Position destination);
	void RemoveDeadRobots();
	void CheckWin();
	void ReplacePlayer(const Robot& previous);
	bool Contains(const Robot& robot) const;
 private:
	friend class Manager;
	bool DestroyFactoryAt(Position position);
	void GiveRandomStatus(Robot& robot);
	void GiveStatus(Robot& robot, StatusType type);
	GameRules rules_;
	bool ability_used_ = false;
	Field field_;
	std::list<Robot> robots_;
	std::vector<Factory> factories_;
	int turn_;
	std::mt19937 random_;
	LevelState state_ = LevelState::kRunning;
};
#endif
