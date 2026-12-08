#include "manager.h"
#include "constants.h"
#include <algorithm>
#include <limits>
namespace { const Constants constants; }
Manager::Manager(Level& level):level_(level) {}
Position Manager::Direction(Position from, Position to) const { return {(to.x>from.x)-(to.x<from.x),(to.y>from.y)-(to.y<from.y)}; }
void Manager::ExecuteTurn() {
	if (level_.state_!=LevelState::kRunning) return;
	EnemyTurn(); FriendTurn(); FactoryTurn(); RegenerateEnergy();
	if (level_.rules_.Has(GameRules::kRandomStatus) && level_.get_player().IsAlive())
		level_.GiveRandomStatus(level_.get_player());
	level_.ability_used_ = false;
	for (Robot& robot:level_.robots_) if (robot.IsAlive()) robot.ProcessStatuses();
	level_.RemoveDeadRobots();
	if (level_.turn_ < std::numeric_limits<int>::max()) ++level_.turn_;
	level_.CheckWin();
}
void Manager::EnemyTurn() {
	Robot& player=level_.get_player();
	for (Robot& robot:level_.robots_) {
		if (!player.IsAlive()) return;
		if (!robot.IsEnemy() || !robot.IsAlive()) continue;
		const Position target=player.get_state().position;
		Position current=robot.get_state().position;
		if (robot.HasAbility(AbilityType::kHeal) && robot.get_state().max_health-robot.get_state().health>=robot.AbilityPower(AbilityType::kHeal)) level_.UseAbility(robot,AbilityType::kHeal,current);
		if (robot.HasAbility(AbilityType::kTeleport) && !current.Within(target,constants.kTeleportRadius)) {
			Position direction=Direction(current,target);
			level_.UseAbility(robot,AbilityType::kTeleport,{current.x+direction.x*constants.kTeleportRadius,current.y+direction.y*constants.kTeleportRadius});
		}
		if (robot.IsSlowed()) continue;
		current=robot.get_state().position; Position delta=Direction(current,target);
		Position next{current.x+delta.x,current.y+delta.y};
		if (!level_.field_.IsPassable(next.x,next.y)) continue;
		Robot* other=level_.FindRobotAt(next);
		if (other) { if (!other->IsEnemy()) robot.Interact(*other); }
		else level_.MoveRobot(robot,next);
	}
}
void Manager::FriendTurn() {
	for (Robot& robot:level_.robots_) {
		if (!robot.IsFriend() || !robot.IsAlive() || robot.IsSlowed()) continue;
		const Position current=robot.get_state().position, home=robot.get_state().home;
		Position delta=current==home ? Position{1,0}:Direction(current,home);
		level_.MoveRobot(robot,{current.x+delta.x,current.y+delta.y});
	}
}
void Manager::FactoryTurn() {
	for (Factory& factory:level_.factories_) {
		if (!factory.Tick()) continue;
		bool created=false;
		for (int dy=-1;dy<=2 && !created;++dy) for(int dx=-1;dx<=2 && !created;++dx) {
			Position pos{factory.get_x()+dx,factory.get_y()+dy};
			if (!level_.CanOccupy(pos)) continue;
			level_.AddEnemy(pos,1,true); level_.ApplyCellStatus(level_.robots_.back()); created=true;
		}
	}
}
void Manager::RegenerateEnergy() { for (Robot& robot:level_.robots_) if (robot.IsAlive()) robot.IncreaseEnergy(constants.kEnergyRegenPerTurn); }
