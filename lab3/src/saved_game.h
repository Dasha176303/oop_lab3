#ifndef LAB3_SAVED_GAME_H_
#define LAB3_SAVED_GAME_H_
#include <string>
#include "level.h"
struct SavedGame {
	std::string mode;
	int index;
	Level level;
};
#endif
