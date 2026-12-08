#ifndef LAB3_STATUS_STATE_H_
#define LAB3_STATUS_STATE_H_
#include "types.h"
struct StatusState {
	StatusType type;
	int value;
	bool fresh;
};
#endif
