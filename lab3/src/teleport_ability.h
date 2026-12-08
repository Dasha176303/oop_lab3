#ifndef LAB3_TELEPORT_ABILITY_H_
#define LAB3_TELEPORT_ABILITY_H_
#include "robot.h"
#include "constants.h"
#include "ability.h"
#include "position.h"
class TeleportAbility : public Ability {
 private:
	friend class AbilityExecutor;
	TeleportAbility(Robot& user, Position destination) : user_(user), destination_(destination) {}
	bool Use() override {
		if (!user_.IsAlive() || !user_.SpendEnergy(user_.AbilityPower(AbilityType::kTeleport))) return false;
		user_.SetPosition(destination_); return true;
	}
	Robot& user_;
	Position destination_;
};
#endif
