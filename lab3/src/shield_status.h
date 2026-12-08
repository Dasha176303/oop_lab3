#ifndef LAB3_SHIELD_STATUS_H_
#define LAB3_SHIELD_STATUS_H_
#include <algorithm>
#include <stdexcept>
#include "status.h"
#include "damage_effect.h"
class ShieldStatus : public Status, public DamageEffect {
 public:
	ShieldStatus(int points) : points_(points) { if (points <= 0) throw std::invalid_argument("shield points"); }
	StatusType get_type() const override { return StatusType::kShield; }
	int get_value() const override { return points_; }
	void Merge(const Status& other) override { if (other.get_type() != get_type()) throw std::invalid_argument("status type"); points_ = static_cast<int>(std::min(100000LL, static_cast<long long>(points_) + other.get_value())); }
	bool IsFinished() const override { return get_value() == 0; }
	int Absorb(int damage) override { const int absorbed = std::min(points_, std::max(0, damage)); points_ -= absorbed; return damage - absorbed; }
 private:
	int points_;
};
#endif
