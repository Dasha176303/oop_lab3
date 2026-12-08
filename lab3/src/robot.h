#ifndef LAB3_ROBOT_H_
#define LAB3_ROBOT_H_
#include "robot_state.h"
#include "status_manager.h"
class Robot {
 public:
	Robot(RobotState state);
	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;
	const RobotState& get_state() const { return state_; }
	const StatusManager& get_statuses() const { return statuses_; }
	bool IsAlive() const { return state_.health > 0; }
	bool IsEnemy() const { return state_.team == RobotTeam::kEnemy; }
	bool IsFriend() const { return state_.team == RobotTeam::kFriendly; }
	void ReduceHealth(int damage);
	void IncreaseHealth(int amount);
	bool SpendEnergy(int cost);
	void IncreaseEnergy(int amount);
	void IncreaseExperience(int amount);
	void Attack(Robot& target, int damage);
	void Interact(Robot& target);
	bool IsSlowed() const { return statuses_.BlocksMovement(); }
	bool ConsumeOverload() { return statuses_.ConsumeOverload(); }
	void ProcessStatuses() { statuses_.Tick(); }
	void AddStatus(StatusState state);
	bool HasAbility(AbilityType type) const;
	void LearnAbility(AbilityType type);
	bool UpgradeAbility(AbilityType type);
	int AbilityPower(AbilityType type) const;
	bool ChooseUpgrade(AbilityType type, bool allow_upgrade = true);
	void SkipUnavailableUpgrades();
 private:
	friend class Level;
	friend class TeleportAbility;
	void SetPosition(Position position) { state_.position = position; }
	void IncreaseRank();
	RobotState state_;
	StatusManager statuses_;
};
#endif
