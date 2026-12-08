#ifndef LAB3_STATUS_MANAGER_H_
#define LAB3_STATUS_MANAGER_H_
#include <vector>
#include "status.h"
class Robot;
class StatusManager {
 public:
	StatusManager() = default;
	~StatusManager();
	StatusManager(const StatusManager&) = delete;
	StatusManager& operator=(const StatusManager&) = delete;
	void Add(Robot& robot, StatusState state);
	void Clear();
	void Tick();
	bool BlocksMovement() const;
	bool ConsumeOverload();
	int Absorb(int damage);
	int Value(StatusType type) const;
	std::vector<StatusState> Snapshot() const;
 private:
	void RemoveFinished();
	Status* Create(Robot& robot, StatusState state) const;
	std::vector<Status*> statuses_;
};

inline StatusManager::~StatusManager() { Clear(); }

#endif
