#include "field.h"
#include <stdexcept>
#include "constants.h"

namespace {
const Constants constants;
}

Field::Field(int width, int height) : width_(width), height_(height) {
	if (width_ < constants.kMinFieldSize) width_ = constants.kMinFieldSize;
	if (width_ > constants.kMaxFieldSize) width_ = constants.kMaxFieldSize;
	if (height_ < constants.kMinFieldSize) height_ = constants.kMinFieldSize;
	if (height_ > constants.kMaxFieldSize) height_ = constants.kMaxFieldSize;
	cells_.resize(height_, std::vector<Cell>(width_));
}
int Field::get_width() const { return width_; }
int Field::get_height() const { return height_; }
const Cell& Field::GetCell(int x, int y) const {
	if (!InBounds(x, y)) throw std::out_of_range("Cell outside field");
	return cells_[y][x];
}
bool Field::InBounds(int x, int y) const {
	return x >= 0 && y >= 0 && x < width_ && y < height_;
}
bool Field::IsPassable(int x, int y) const {
	return InBounds(x, y) && cells_[y][x].get_is_passable();
}
void Field::SetPassable(int x, int y, bool value) {
	if (InBounds(x, y)) cells_[y][x].SetPassable(value);
}

Cell& Field::GetMutableCell(int x, int y) {
	if (!InBounds(x, y)) throw std::out_of_range("Cell outside field");
	return cells_[y][x];
}
