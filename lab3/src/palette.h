#ifndef LAB3_PALETTE_H_
#define LAB3_PALETTE_H_
#include <stdexcept>
#include <array>
#include <string>
enum class CellKind { kPlayer, kEnemy, kFriend, kFactory, kWall, kEmpty, kStatus };
class Palette {
 public:
	Palette() {
		for(auto& row:symbols_) row={'P','E','F','Z','#','.','.'};
		colors_[1][static_cast<int>(CellKind::kEnemy)]=31;
		colors_[2][static_cast<int>(CellKind::kWall)]=33;
		colors_[3][static_cast<int>(CellKind::kStatus)]=35;
	}
	char Symbol(int mode,CellKind kind) const { return symbols_.at(mode).at(static_cast<int>(kind)); }
	int Color(int mode,CellKind kind) const { return colors_.at(mode).at(static_cast<int>(kind)); }
	void Set(int mode,CellKind kind,char symbol,int color) {
		if(symbol<33 || symbol>126 || (color!=0 && (color<30 || color>37) && (color<90 || color>97))) throw std::invalid_argument("invalid style");
		symbols_.at(mode).at(static_cast<int>(kind))=symbol;
		colors_.at(mode).at(static_cast<int>(kind))=color;
	}
 private:
	std::array<std::array<char,7>,4> symbols_;
	std::array<std::array<int,7>,4> colors_{};
};
#endif
