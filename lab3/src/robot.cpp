#include "robot.h"
#include "constants.h"
#include <algorithm>
#include <stdexcept>
namespace { const Constants constants; }
Robot::Robot(RobotState state) : state_(state) {
	const int limit = 1000000;
	if (state.team < RobotTeam::kPlayer || state.team > RobotTeam::kFriendly ||
			state.max_health < 1 || state.max_health > limit || state.health < 0 || state.health > state.max_health ||
			state.attack < 0 || state.attack > limit || state.max_energy < 0 || state.max_energy > limit ||
			state.energy < 0 || state.energy > state.max_energy || state.rank < 1 || state.rank > 10000 ||
			state.next_rank < 1 || state.next_rank > limit || state.experience < 0 || state.experience >= state.next_rank ||
			state.pending < 0 || state.pending >= state.rank || (state.team != RobotTeam::kPlayer && state.pending != 0))
		throw std::invalid_argument("invalid robot state");
	for (int level : state.abilities) if (level < 0 || level > 10000) throw std::invalid_argument("ability level");
}
void Robot::ReduceHealth(int damage) { if (damage > 0) state_.health = std::max(0, state_.health - statuses_.Absorb(damage)); }
void Robot::IncreaseHealth(int amount) { if (amount > 0) state_.health += std::min(amount, state_.max_health - state_.health); }
bool Robot::SpendEnergy(int cost) { if (cost < 0 || state_.energy < cost) return false; state_.energy -= cost; return true; }
void Robot::IncreaseEnergy(int amount) { if (amount > 0) state_.energy += std::min(amount, state_.max_energy - state_.energy); }
void Robot::IncreaseExperience(int amount) {
	if (amount <= 0) return;
	state_.experience += std::min(amount, 1000000);
	while (state_.experience >= state_.next_rank) {
		state_.experience -= state_.next_rank;
		if (state_.rank >= 10000) { state_.experience = 0; break; }
		IncreaseRank();
	}
}
void Robot::IncreaseRank() {
	++state_.rank;
	if (state_.team == RobotTeam::kPlayer) ++state_.pending;
	state_.max_health = std::min(1000000, state_.max_health + constants.kHealthRankIncrease);
	state_.health = state_.max_health;
	state_.attack = std::min(1000000, state_.attack + constants.kAttackRankIncrease);
	state_.next_rank = std::min(1000000, state_.next_rank + constants.kExperienceRankIncrease);
}
void Robot::Attack(Robot& target, int damage) {
	const bool alive = target.IsAlive();
	target.ReduceHealth(damage);
	if (alive && !target.IsAlive() && target.state_.team != state_.team &&
			(IsEnemy() || target.IsEnemy())) IncreaseExperience(constants.kExperienceForKill);
}
void Robot::Interact(Robot& target) {
	if (state_.team != target.state_.team && (IsEnemy() || target.IsEnemy())) Attack(target, state_.attack);
	else target.IncreaseHealth(constants.kHealValue);
}
void Robot::AddStatus(StatusState state) {
	if (state.value < 1 || state.value > 100000 || (state.type == StatusType::kOverload && state.value != 1) ||
			((state.type == StatusType::kOverload || state.type == StatusType::kShield) && state.fresh))
		throw std::invalid_argument("invalid status state");
	statuses_.Add(*this, state);
}
bool Robot::HasAbility(AbilityType type) const { int i = static_cast<int>(type); return i >= 0 && i < 4 && state_.abilities[i] > 0; }
void Robot::LearnAbility(AbilityType type) { int i = static_cast<int>(type); if (i >= 0 && i < 4 && !HasAbility(type)) state_.abilities[i] = 1; }
bool Robot::UpgradeAbility(AbilityType type) {
	if (!HasAbility(type)) return false;
	int& level = state_.abilities[static_cast<int>(type)];
	if (level >= 10000 || (type == AbilityType::kTeleport && AbilityPower(type) == constants.kMinTeleportCost)) return false;
	++level; return true;
}
int Robot::AbilityPower(AbilityType type) const {
	const int upgrades = HasAbility(type) ? state_.abilities[static_cast<int>(type)] - 1 : 0;
	switch (type) {
		case AbilityType::kArea: return constants.kAreaRadius + upgrades * constants.kRadiusUpgrade;
		case AbilityType::kRanged: return constants.kRangedDamage + upgrades * constants.kDamageUpgrade;
		case AbilityType::kHeal: return constants.kAbilityHeal + upgrades * constants.kHealUpgrade;
		case AbilityType::kTeleport: return std::max(constants.kMinTeleportCost, constants.kTeleportCost - upgrades * constants.kTeleportDiscount);
	}
	throw std::invalid_argument("unknown ability");
}
bool Robot::ChooseUpgrade(AbilityType type, bool allow_upgrade) {
	if (state_.pending == 0 || type < AbilityType::kArea || type > AbilityType::kTeleport) return false;
	if (HasAbility(type)) { if (!allow_upgrade || !UpgradeAbility(type)) return false; } else LearnAbility(type);
	--state_.pending; return true;
}

void Robot::SkipUnavailableUpgrades() {
	for (int ability : state_.abilities) if (ability == 0) return;
	state_.pending = 0;
}
