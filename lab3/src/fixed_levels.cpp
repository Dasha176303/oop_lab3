#include "fixed_levels.h"
#include <fstream>
#include <stdexcept>
#include <utility>
#include "constants.h"
FixedLevels::FixedLevels(const std::string& path) {
	std::ifstream input(path);
	int count=0;
	if (!(input>>count) || count<1 || count>100) throw std::runtime_error("invalid levels file");
	for (int i=0;i<count;++i) {
		int w=0,h=0;
		if (!(input>>w>>h) || w<10 || w>35 || h<10 || h>35) throw std::runtime_error("invalid map size");
		std::vector<std::string> map(h);
		for (auto& row:map) if (!(input>>row) || static_cast<int>(row.size())!=w || row.find_first_not_of(".PEF#Zsobh")!=std::string::npos) throw std::runtime_error("invalid map row");
		int players = 0, enemies = 0;
		std::vector<std::vector<bool>> occupied(h, std::vector<bool>(w, false));
		for (int y = 0; y < h; ++y) {
			for (int x = 0; x < w; ++x) {
				char symbol = map[y][x];
				if (symbol == 'P') ++players;
				if (symbol == 'E') ++enemies;
				if (symbol == 'Z') {
					if (x + 1 >= w || y + 1 >= h || map[y][x + 1] != '.' ||
							map[y + 1][x] != '.' || map[y + 1][x + 1] != '.')
						throw std::runtime_error("factory footprint must be empty");
					for (int dy = 0; dy < 2; ++dy) {
						for (int dx = 0; dx < 2; ++dx) {
							if (occupied[y + dy][x + dx]) throw std::runtime_error("factory overlap");
							occupied[y + dy][x + dx] = true;
						}
					}
				}
			}
		}
		if (players != 1 || enemies == 0)
			throw std::runtime_error("map needs one player and enemies");
		maps_.push_back(std::move(map));
	}
	std::string extra; if (input>>extra) throw std::runtime_error("extra map data");
}
bool FixedLevels::HasLevel(int index) const { return index>=0 && index<static_cast<int>(maps_.size()); }
Level FixedLevels::Create(int index, unsigned int seed, GameRules rules) const {
	if (!HasLevel(index)) throw std::out_of_range("level index");
	const auto& map=maps_[index];
	const int w=static_cast<int>(map.front().size()),h=static_cast<int>(map.size());
	Level level(w,h,0,rules);
	level.Seed(seed);
	for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
		Position pos{x,y}; char c=map[y][x];
		switch(c) {
			case '#': level.SetWall(pos); break;
			case 'P': level.AddPlayer(pos); break;
			case 'E': level.AddEnemy(pos); break;
			case 'F': level.AddFriend(pos); break;
			case 's': level.AddCellStatus(pos,StatusType::kSlow); break;
			case 'o': level.AddCellStatus(pos,StatusType::kOverload); break;
			case 'b': level.AddCellStatus(pos,StatusType::kBurn); break;
			case 'h': level.AddCellStatus(pos,StatusType::kShield); break;
			case 'Z': level.AddFactory(pos, Constants().kFactoryPeriod); break;
			case '.': break;
		}
	}
	return level;
}
