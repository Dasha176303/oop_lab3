#ifndef LAB3_SLOW_STATUS_H_
#define LAB3_SLOW_STATUS_H_
#include <stdexcept>
#include "status.h"
#include "effect_duration.h"
#include "turn_effect.h"
#include "movement_effect.h"
class SlowStatus : public Status, public TurnEffect, public MovementEffect {
 public:
	SlowStatus(int turns, bool fresh) : duration_(turns, fresh) {}
	StatusType get_type() const override { return StatusType::kSlow; }
	int get_value() const override { return duration_.get_turns(); }
	void Merge(const Status& other) override { if (other.get_type() != get_type()) throw std::invalid_argument("status type"); duration_.Extend(other.get_value()); }
	bool IsFinished() const override { return get_value() == 0; }
	void Tick() override { duration_.Tick(); }
	bool IsFresh() const override { return duration_.IsFresh(); }
	bool BlocksMovement() const override { return duration_.get_turns() > 0; }
 private:
	EffectDuration duration_;
};
#endif
