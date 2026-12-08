#ifndef LAB3_ROBOT_STATE_H_
#define LAB3_ROBOT_STATE_H_
#include <array>
#include "position.h"
#include "types.h"
#include "constants.h"
struct RobotState {
	RobotTeam team = RobotTeam::kPlayer;
	Position position, home;
	int health = Constants().kPlayerHealth, max_health = Constants().kPlayerHealth;
	int attack = Constants().kPlayerAttack;
	int energy = Constants().kPlayerInitialEnergy, max_energy = Constants().kPlayerMaxEnergy;
	int experience = Constants().kInitialExperience, rank = Constants().kInitialRank;
	int next_rank = Constants().kExperienceForRank, pending = 0;
	std::array<int, 4> abilities{};
};
#endif
