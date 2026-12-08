#include "status.h"
#include "ability_effect.h"
#include "damage_effect.h"
#include "movement_effect.h"
#include "turn_effect.h"
#include "status_manager.h"
#include "slow_status.h"
#include "overload_status.h"
#include "burn_status.h"
#include "shield_status.h"
#include <stdexcept>

void StatusManager::Clear() { for (Status* status : statuses_) delete status; statuses_.clear(); }
Status* StatusManager::Create(Robot& robot, StatusState state) const {
	switch (state.type) {
		case StatusType::kSlow: return new SlowStatus(state.value, state.fresh);
		case StatusType::kOverload: return new OverloadStatus(state.value == 1);
		case StatusType::kBurn: return new BurnStatus(robot, state.value, state.fresh);
		case StatusType::kShield: return new ShieldStatus(state.value);
	}
	throw std::invalid_argument("unknown status");
}
void StatusManager::Add(Robot& robot, StatusState state) {
	RemoveFinished();
	Status* added = Create(robot, state);
	try {
		for (Status* current : statuses_) {
			if (current->get_type() == added->get_type()) {
				current->Merge(*added); delete added; return;
			}
		}
		statuses_.push_back(added);
	} catch (...) { delete added; throw; }
}
void StatusManager::RemoveFinished() {
	for (auto it = statuses_.begin(); it != statuses_.end();) {
		if ((*it)->IsFinished()) { delete *it; it = statuses_.erase(it); }
		else ++it;
	}
}
void StatusManager::Tick() {
	for (Status* status : statuses_) {
		if (auto* effect = dynamic_cast<TurnEffect*>(status)) effect->Tick();
	}
	RemoveFinished();
}
bool StatusManager::BlocksMovement() const {
	for (const Status* status : statuses_)
		if (auto* effect = dynamic_cast<const MovementEffect*>(status))
			if (effect->BlocksMovement()) return true;
	return false;
}
bool StatusManager::ConsumeOverload() {
	bool blocked = false;
	for (Status* status : statuses_)
		if (auto* effect = dynamic_cast<AbilityEffect*>(status)) blocked = effect->Consume() || blocked;
	RemoveFinished();
	return blocked;
}
int StatusManager::Absorb(int damage) {
	for (Status* status : statuses_)
		if (auto* effect = dynamic_cast<DamageEffect*>(status)) damage = effect->Absorb(damage);
	return damage;
}
int StatusManager::Value(StatusType type) const {
	for (const Status* status : statuses_) if (status->get_type() == type) return status->get_value();
	return 0;
}
std::vector<StatusState> StatusManager::Snapshot() const {
	std::vector<StatusState> result;
	for (const Status* status : statuses_) {
		if (status->IsFinished()) continue;
		auto* effect = dynamic_cast<const TurnEffect*>(status);
		result.push_back({status->get_type(), status->get_value(), effect && effect->IsFresh()});
	}
	return result;
}
