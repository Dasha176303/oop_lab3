#ifndef LAB1_CELL_H_
#define LAB1_CELL_H_
#include <stdexcept>
#include <vector>
#include "types.h"
class Cell {
 public:
	Cell(bool is_passable = true) : is_passable_(is_passable) {}
	bool get_is_passable() const { return is_passable_; }
	void SetPassable(bool value) {
		if (!value && !statuses_.empty()) throw std::invalid_argument("status cell must be passable");
		is_passable_ = value;
	}
	void AddStatus(StatusType status) { if (status < StatusType::kSlow || status > StatusType::kShield || statuses_.size() >= 2 || !is_passable_) throw std::invalid_argument("cell status"); statuses_.push_back(status); }
	bool HasStatuses() const { return !statuses_.empty(); }
	const std::vector<StatusType>& get_statuses() const { return statuses_; }
	StatusType TakeStatus(int index) {
		if (index < 0 || index >= static_cast<int>(statuses_.size()))
			throw std::out_of_range("invalid status index");
		const StatusType result = statuses_[index];
		statuses_.erase(statuses_.begin() + index);
		return result;
	}
 private:
	bool is_passable_;
	std::vector<StatusType> statuses_;
};
#endif
