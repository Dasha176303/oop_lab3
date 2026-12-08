#ifndef LAB3_EFFECT_DURATION_H_
#define LAB3_EFFECT_DURATION_H_
#include <algorithm>
#include <stdexcept>
class EffectDuration {
 public:
	EffectDuration(int turns, bool fresh) : turns_(turns), fresh_(fresh) {
		if (turns < 1 || turns > 100000) throw std::invalid_argument("invalid duration");
	}
	int get_turns() const { return turns_; }
	bool IsFresh() const { return fresh_; }
	void Extend(int turns) {
		if (turns > 0) turns_ = static_cast<int>(std::min(100000LL, static_cast<long long>(turns_) + turns));
	}
	bool Tick() {
		if (fresh_) { fresh_ = false; return false; }
		if (turns_ == 0) return false;
		--turns_;
		return true;
	}
 private:
	int turns_;
	bool fresh_;
};
#endif
