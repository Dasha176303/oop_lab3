#ifndef LAB3_AREA_ATTACK_H_
#define LAB3_AREA_ATTACK_H_
#include "robot.h"
#include "constants.h"
#include "ability.h"
#include <vector>
class AreaAttack : public Ability {
 public:
	AreaAttack(Robot& user, const std::vector<Robot*>& targets) : user_(user), targets_(targets) {}
	bool Use() override {
		if (!user_.IsAlive() || !user_.SpendEnergy(Constants().kAreaCost)) return false;
		for (Robot* target : targets_) if (target && target != &user_ && target->IsAlive()) user_.Attack(*target, Constants().kAreaDamage);
		return true;
	}
 private:
	Robot& user_;
	std::vector<Robot*> targets_;
};
#endif
