#ifndef LAB3_OVERLOAD_STATUS_H_
#define LAB3_OVERLOAD_STATUS_H_
#include <algorithm>
#include <stdexcept>
#include "status.h"
#include "ability_effect.h"
class OverloadStatus : public Status, public AbilityEffect {
 public:
	OverloadStatus(bool active) : active_(active) { if (!active) throw std::invalid_argument("inactive overload"); }
	StatusType get_type() const override { return StatusType::kOverload; }
	int get_value() const override { return active_ ? 1 : 0; }
	void Merge(const Status& other) override { if (other.get_type() != get_type()) throw std::invalid_argument("status type"); active_ = active_ || other.get_value() != 0; }
	bool IsFinished() const override { return get_value() == 0; }
	bool Consume() override { const bool result = active_; active_ = false; return result; }
 private:
	bool active_;
};
#endif
