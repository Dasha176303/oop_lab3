#ifndef LAB1_FACTORY_H_
#define LAB1_FACTORY_H_
#include "constants.h"
#include <stdexcept>
class Factory {
 public:
	Factory(int x, int y, int period, int counter = 0) : x_(x), y_(y), period_(period > 0 ? period : Constants().kMinPositive),
				counter_(counter) { if (period <= 0 || counter < 0 || counter >= period) throw std::invalid_argument("factory counter"); }
	int get_x() const { return x_; }
	int get_y() const { return y_; }
	int get_period() const { return period_; }
	bool Tick() {
		++counter_;
		if (counter_ < period_) return false;
		counter_ = Constants().kInitialTurn;
		return true;
	}
	int get_counter() const { return counter_; }
 private:
	int x_;
	int y_;
	int period_;
	int counter_;
};
#endif
