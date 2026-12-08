#ifndef LAB1_FIELD_H_
#define LAB1_FIELD_H_
#include <vector>
#include "cell.h"
class Field {
 public:
	Field(int width, int height);
	int get_width() const;
	int get_height() const;
	const Cell& GetCell(int x, int y) const;
	bool IsPassable(int x, int y) const;
	bool InBounds(int x, int y) const;
	void SetPassable(int x, int y, bool value);
	Cell& GetMutableCell(int x, int y);
 private:
	int width_;
	int height_;
	std::vector<std::vector<Cell>> cells_;
};
#endif
