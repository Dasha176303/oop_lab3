#ifndef LAB3_ABILITY_EXECUTOR_H_
#define LAB3_ABILITY_EXECUTOR_H_
#include "types.h"
#include "position.h"
class Level;
class Robot;
class Ability;
class AbilityExecutor {
 private:
	friend class Level;
	AbilityExecutor(Level& level);
	bool Use(Robot& robot, AbilityType type, Position destination);
	bool Execute(Ability& ability) const;
	Level& level_;
};
#endif
