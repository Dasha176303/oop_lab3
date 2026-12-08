#ifndef LAB3_BURN_STATUS_H_
#define LAB3_BURN_STATUS_H_
#include <stdexcept>
#include "robot.h"
#include "constants.h"
#include "status.h"
#include "effect_duration.h"
#include "turn_effect.h"
class BurnStatus : public Status, public TurnEffect {
 public:
	BurnStatus(Robot& robot, int turns, bool fresh) : robot_(robot), duration_(turns, fresh) {}
	StatusType get_type() const override { return StatusType::kBurn; }
	int get_value() const override { return duration_.get_turns(); }
	void Merge(const Status& other) override { if (other.get_type() != get_type()) throw std::invalid_argument("status type"); duration_.Extend(other.get_value()); }
	bool IsFinished() const override { return get_value() == 0; }
	void Tick() override { if (duration_.Tick()) robot_.ReduceHealth(Constants().kBurnDamage); }
	bool IsFresh() const override { return duration_.IsFresh(); }
 private:
	Robot& robot_;
	EffectDuration duration_;
};
#endif
