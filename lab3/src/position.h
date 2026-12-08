#ifndef LAB3_POSITION_H_
#define LAB3_POSITION_H_
#include <cstdlib>
struct Position {
	int x = 0;
	int y = 0;
	bool operator==(const Position& other) const { return x == other.x && y == other.y; }
	bool Within(const Position& other, int radius) const {
		return std::abs(static_cast<long long>(x) - other.x) <= radius &&
					 std::abs(static_cast<long long>(y) - other.y) <= radius;
	}
};
#endif
