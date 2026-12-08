#include "level.h"
#include "ability_executor.h"
#include "constants.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
namespace { const Constants constants; }
Level::Level(int width, int height, int turn, GameRules rules)
		: rules_(rules), field_(width, height), turn_(turn) {
	if (width != field_.get_width() || height != field_.get_height() || turn < 0) throw std::invalid_argument("invalid level size or turn");
}
void Level::RestoreAbilityUsed(bool used) {
	if (used && !rules_.Has(GameRules::kOneAbility))
		throw std::invalid_argument("invalid ability usage flag");
	ability_used_ = used;
}
bool Level::Contains(const Robot& robot) const {
	for (const Robot& member : robots_) if (&member == &robot) return true;
	return false;
}
int Level::RandomIndex(int count) {
	if (count < 1) throw std::invalid_argument("empty random selection");
	std::uniform_int_distribution<int> distribution(0, count - 1);
	return distribution(random_);
}
const Robot& Level::get_player() const {
	for (const Robot& robot : robots_) if (robot.get_state().team == RobotTeam::kPlayer) return robot;
	throw std::logic_error("missing player");
}
Robot& Level::get_player() {
	for (Robot& robot : robots_) if (robot.get_state().team == RobotTeam::kPlayer) return robot;
	throw std::logic_error("missing player");
}
bool Level::CanOccupy(Position position) const {
	if (!field_.IsPassable(position.x, position.y)) return false;
	for (const Robot& robot : robots_) if (robot.IsAlive() && robot.get_state().position == position) return false;
	return true;
}
Robot* Level::FindRobotAt(Position position) {
	for (Robot& robot : robots_) if (robot.IsAlive() && robot.get_state().position == position) return &robot;
	return nullptr;
}
std::vector<Robot*> Level::TargetsAround(const Robot& user, int radius) {
	std::vector<Robot*> targets;
	for (Robot& robot : robots_) if (&robot != &user && robot.IsAlive() && robot.get_state().position.Within(user.get_state().position, radius)) targets.push_back(&robot);
	return targets;
}
Robot& Level::AddRobot(RobotState state) {
	if (!CanOccupy(state.position) || !field_.InBounds(state.home.x, state.home.y) || state.health <= 0) throw std::invalid_argument("invalid robot position or health");
	if (state.team == RobotTeam::kPlayer) for (const Robot& robot : robots_) if (robot.get_state().team == RobotTeam::kPlayer) throw std::invalid_argument("duplicate player");
	robots_.emplace_back(state);
	return robots_.back();
}
void Level::AddPlayer(Position position) { RobotState state; state.position = state.home = position; AddRobot(state); }
void Level::AddEnemy(Position position, int rank, bool from_factory) {
	RobotState state;
	state.team = RobotTeam::kEnemy; state.position = state.home = position;
	state.rank = std::min(10000, std::max(1, rank));
	const int health = (from_factory ? constants.kFactoryRobotHealth : constants.kEnemyHealth)
			+ (state.rank - 1) * constants.kHealthRankIncrease;
	state.health = state.max_health = rules_.EnemyStrength(health);
	state.attack = rules_.EnemyStrength(constants.kEnemyAttack + (state.rank - 1) * constants.kAttackRankIncrease);
	state.energy = state.max_energy = constants.kEnemyEnergy;
	state.next_rank = std::min(1000000, constants.kExperienceForRank + (state.rank - 1) * constants.kExperienceRankIncrease);
	Robot& robot = AddRobot(state);
	robot.LearnAbility(RandomIndex(2) == 0 ? AbilityType::kHeal : AbilityType::kTeleport);
}
void Level::AddFriend(Position position) {
	RobotState state; state.team = RobotTeam::kFriendly; state.position = state.home = position;
	state.health = state.max_health = constants.kFriendHealth; state.attack = constants.kFriendAttack;
	state.energy = state.max_energy = constants.kFriendEnergy; AddRobot(state);
}
void Level::SetWall(Position position) {
	if (!CanOccupy(position) || field_.GetCell(position.x, position.y).HasStatuses()) throw std::invalid_argument("invalid wall");
	field_.SetPassable(position.x, position.y, false);
}
void Level::AddFactory(Position position, int period) {
	if (!field_.InBounds(position.x, position.y)) throw std::invalid_argument("factory location");
	for (int dy = 0; dy < constants.kFactorySize; ++dy) for (int dx = 0; dx < constants.kFactorySize; ++dx) {
		Position cell{position.x+dx,position.y+dy};
		if (!CanOccupy(cell) || field_.GetCell(cell.x, cell.y).HasStatuses()) throw std::invalid_argument("factory location");
	}
	factories_.emplace_back(position.x, position.y, period);
	for (int dy = 0; dy < constants.kFactorySize; ++dy) for (int dx = 0; dx < constants.kFactorySize; ++dx) field_.SetPassable(position.x+dx,position.y+dy,false);
}
void Level::RestoreFactory(const Factory& factory) {
	const int x = factory.get_x(), y = factory.get_y();
	if (!field_.InBounds(x,y) || !field_.InBounds(x+1,y+1)) throw std::invalid_argument("factory bounds");
	for (const Factory& other : factories_) if (Position{x,y}.Within({other.get_x(),other.get_y()},1)) throw std::invalid_argument("factory overlap");
	for (int dy=0;dy<2;++dy) for (int dx=0;dx<2;++dx) if (field_.IsPassable(x+dx,y+dy)) throw std::invalid_argument("factory cells");
	factories_.push_back(factory);
}
bool Level::DestroyFactoryAt(Position position) {
	for (auto it=factories_.begin();it!=factories_.end();++it) {
		const int x=it->get_x(), y=it->get_y();
		if (position.x>=x && position.x<x+2 && position.y>=y && position.y<y+2) {
			factories_.erase(it);
			for (int dy=0;dy<2;++dy) for (int dx=0;dx<2;++dx) field_.SetPassable(x+dx,y+dy,true);
			return true;
		}
	}
	return false;
}
void Level::AddCellStatus(Position position, StatusType type) { field_.GetMutableCell(position.x,position.y).AddStatus(type); }
void Level::GenerateCellStatuses(int difficulty) {
	std::vector<Position> available;
	for (int y = 0; y < field_.get_height(); ++y) {
		for (int x = 0; x < field_.get_width(); ++x) {
			if (CanOccupy({x,y}) && !field_.GetCell(x,y).HasStatuses())
				available.push_back({x,y});
		}
	}
	const int total = static_cast<int>(available.size());
	const int count = std::min(total / 2 - (total > 1 ? 1 : 0),
														 32 + 8 * std::min(std::max(0, difficulty), 100));
	for (int i = 0; i < count; ++i) {
		const int index = i + RandomIndex(total - i);
		std::swap(available[i], available[index]);
		AddCellStatus(available[i], static_cast<StatusType>(RandomIndex(constants.kStatusKinds)));
		if (i < count / 5)
			AddCellStatus(available[i], static_cast<StatusType>(RandomIndex(constants.kStatusKinds)));
	}
}
void Level::ApplyCellStatus(Robot& robot) {
	if (!Contains(robot) || !robot.IsAlive()) return;
	Position pos=robot.get_state().position;
	Cell& cell=field_.GetMutableCell(pos.x,pos.y);
	if (!cell.HasStatuses()) return;
	StatusType type=cell.TakeStatus(RandomIndex(static_cast<int>(cell.get_statuses().size())));
	GiveStatus(robot, type);
}
void Level::GiveRandomStatus(Robot& robot) {
	GiveStatus(robot, static_cast<StatusType>(RandomIndex(constants.kStatusKinds)));
}
void Level::GiveStatus(Robot& robot, StatusType type) {
	int value=1; bool fresh=false;
	if (type==StatusType::kBurn) { value=constants.kBurnDuration; fresh=true; }
	if (type==StatusType::kSlow) fresh=true;
	if (type==StatusType::kShield) value=constants.kShieldAmount;
	robot.AddStatus({type,value,fresh});
}
void Level::MoveRobot(Robot& robot, Position destination) {
	if (!Contains(robot) || !robot.IsAlive() || robot.IsSlowed() ||
			!robot.get_state().position.Within(destination, 1) || !CanOccupy(destination)) return;
	robot.SetPosition(destination); ApplyCellStatus(robot);
}
void Level::MovePlayer(Position delta) {
	Robot& player=get_player(); if (!player.IsAlive() || player.IsSlowed() || state_!=LevelState::kRunning) return;
	if (!delta.Within({0,0},1) || delta==Position{0,0}) return;
	Position pos=player.get_state().position; Position next{pos.x+delta.x,pos.y+delta.y};
	if (!field_.IsPassable(next.x,next.y)) { DestroyFactoryAt(next); return; }
	Robot* target=FindRobotAt(next);
	if (target) { if (target->IsFriend()) target->Interact(player); else player.Interact(*target); }
	else MoveRobot(player,next);
}
bool Level::UseAbility(Robot& robot, AbilityType type, Position destination) {
	if (!Contains(robot) || state_ != LevelState::kRunning) return false;
	const bool limited = robot.get_state().team == RobotTeam::kPlayer && rules_.Has(GameRules::kOneAbility);
	if (limited && ability_used_) return false;
	AbilityExecutor executor(*this);
	const bool result = executor.Use(robot, type, destination);
	if (result && limited) ability_used_ = true;
	return result;
}
void Level::RemoveDeadRobots() { robots_.remove_if([](const Robot& robot){return !robot.IsAlive() && robot.get_state().team!=RobotTeam::kPlayer;}); }
void Level::CheckWin() {
	if (!get_player().IsAlive()) { state_=LevelState::kLost; return; }
	for (const Robot& robot:robots_) if (robot.IsEnemy() && robot.IsAlive()) { state_=LevelState::kRunning; return; }
	state_=LevelState::kWon;
}
void Level::ReplacePlayer(const Robot& previous) {
	const Position start = get_player().get_state().position;
	RobotState transferred = previous.get_state();
	if (transferred.team != RobotTeam::kPlayer || !previous.IsAlive())
		throw std::invalid_argument("invalid transferred player");
	transferred.position = transferred.home = start;
	transferred.energy = transferred.max_energy;
	std::list<Robot> candidate;
	candidate.emplace_back(transferred);
	if (rules_.Has(GameRules::kKeepStatuses)) {
		for (const StatusState& status : previous.get_statuses().Snapshot())
			candidate.back().AddStatus(status);
	}
	robots_.remove_if([](const Robot& robot) { return robot.get_state().team == RobotTeam::kPlayer; });
	robots_.splice(robots_.end(), candidate);
}
