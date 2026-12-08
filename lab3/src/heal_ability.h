#ifndef LAB3_HEAL_ABILITY_H_
#define LAB3_HEAL_ABILITY_H_
#include "robot.h"
#include "constants.h"
#include "ability.h"

class HealAbility : public Ability {
 public:
	HealAbility(Robot& user) : user_(user) {}
	bool Use() override {
		if (!user_.IsAlive() || user_.get_state().health == user_.get_state().max_health || !user_.SpendEnergy(Constants().kHealCost)) return false;
		user_.IncreaseHealth(user_.AbilityPower(AbilityType::kHeal)); return true;
	}
 private:
	Robot& user_;
};
#endif
