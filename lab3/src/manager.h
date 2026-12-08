#ifndef LAB3_MANAGER_H_
#define LAB3_MANAGER_H_
#include "level.h"
class Manager {
 public:
	Manager(Level& level);
	void ExecuteTurn();
 private:
	void EnemyTurn();
	void FriendTurn();
	void FactoryTurn();
	void RegenerateEnergy();
	Position Direction(Position from, Position to) const;
	Level& level_;
};
#endif
