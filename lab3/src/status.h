#ifndef LAB3_STATUS_H_
#define LAB3_STATUS_H_
#include "status_state.h"
class Status {
 public:
	virtual StatusType get_type() const = 0;
	virtual int get_value() const = 0;
	virtual void Merge(const Status& other) = 0;
	virtual bool IsFinished() const = 0;
	virtual ~Status() = 0;
};

inline Status::~Status() = default;

#endif
