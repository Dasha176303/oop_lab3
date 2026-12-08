#ifndef LAB3_FIXED_LEVELS_H_
#define LAB3_FIXED_LEVELS_H_
#include <string>
#include <vector>
#include "level.h"
class FixedLevels {
 public:
	FixedLevels(const std::string& path);
	bool HasLevel(int index) const;
	Level Create(int index, unsigned int seed = std::random_device{}(), GameRules rules = GameRules()) const;
 private:
	std::vector<std::vector<std::string>> maps_;
};
#endif
