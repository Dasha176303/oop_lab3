#ifndef LAB3_SAVE_MANAGER_H_
#define LAB3_SAVE_MANAGER_H_
#include <string>
#include "saved_game.h"
class SaveManager {
 public:
	void Save(const std::string& path, const std::string& mode, int index, const Level& level) const;
	SavedGame Load(const std::string& path) const;
};
#endif
