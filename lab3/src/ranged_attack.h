#ifndef LAB3_RANGED_ATTACK_H_
#define LAB3_RANGED_ATTACK_H_
#include "robot.h"
#include "constants.h"
#include "ability.h"

class RangedAttack : public Ability {
 public:
	RangedAttack(Robot& user, Robot& target) : user_(user), target_(target) {}
	bool Use() override {
		if (!user_.IsAlive() || !target_.IsAlive() || &user_ == &target_ || !user_.SpendEnergy(Constants().kRangedCost)) return false;
		user_.Attack(target_, user_.AbilityPower(AbilityType::kRanged)); return true;
	}
 private:
	Robot& user_;
	Robot& target_;
};
#endif
