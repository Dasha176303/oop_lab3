#ifndef LAB3_RANDOM_LEVELS_H_
#define LAB3_RANDOM_LEVELS_H_
#include <cstdlib>
#include <stdexcept>
#include <algorithm>
#include "level.h"
template<int Count>
class RandomLevels {
 public:
	bool HasLevel(int index) const { return index>=0 && (Count==0 || index<Count); }
	Level Create(int index, unsigned int seed = std::random_device{}(), GameRules rules = GameRules()) const {
		if (!HasLevel(index)) throw std::out_of_range("level index");
		const int size = 15 + std::min(index / 10, 20);
		Level level(size,size,0,rules);
		level.Seed(seed);
		level.AddPlayer({1,1}); level.AddFriend({3,3});
		const int rank=1+std::min(index,9999);
		for(int i=0;i<2+std::min(index,6);++i) {
			std::vector<Position> free_cells;
			for (int y = 2; y < size - 1; ++y) {
				for (int x = 8; x < size; ++x) {
					if (level.CanOccupy({x,y})) free_cells.push_back({x,y});
				}
			}
			Position pos = free_cells[level.RandomIndex(static_cast<int>(free_cells.size()))];
			level.AddEnemy(pos,rank);
		}
		level.AddFactory({6,6},9);
		for(int i=0;i<3+std::min(index,8);++i) {
			Position pos{2+level.RandomIndex(11),2+level.RandomIndex(11)};

			if(level.CanOccupy(pos) && (pos.x%2==0 && pos.y%2==0)) level.SetWall(pos);
		}
		level.GenerateCellStatuses(index);
		return level;
	}
};


using FiniteRandomLevels = RandomLevels<3>;
using EndlessLevels = RandomLevels<0>;
#endif
