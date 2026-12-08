#include "ability.h"
#include "ability_executor.h"
#include "level.h"
#include "heal_ability.h"
#include "ranged_attack.h"
#include "area_attack.h"
#include "teleport_ability.h"
#include "constants.h"

AbilityExecutor::AbilityExecutor(Level& level):level_(level) {}
bool AbilityExecutor::Execute(Ability& ability) const { return ability.Use(); }
bool AbilityExecutor::Use(Robot& robot, AbilityType type, Position destination) {
	if (!robot.IsAlive() || !robot.HasAbility(type) || robot.ConsumeOverload()) return false;
	switch(type) {
		case AbilityType::kHeal: { HealAbility action(robot); return Execute(action); }
		case AbilityType::kRanged: {
			if (!robot.get_state().position.Within(destination,Constants().kRangedRadius)) return false;
			Robot* target=level_.FindRobotAt(destination); if (!target || target==&robot) return false;
			RangedAttack action(robot,*target); return Execute(action);
		}
		case AbilityType::kArea: {
			AreaAttack action(robot,level_.TargetsAround(robot,robot.AbilityPower(type))); return Execute(action);
		}
		case AbilityType::kTeleport: {
			if (!robot.get_state().position.Within(destination,Constants().kTeleportRadius) || !level_.CanOccupy(destination)) return false;
			TeleportAbility action(robot,destination);
			if (!Execute(action)) return false;
			level_.ApplyCellStatus(robot); return true;
		}
	}
	return false;
}
