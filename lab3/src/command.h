#ifndef LAB3_COMMAND_H_
#define LAB3_COMMAND_H_
#include "position.h"
enum class CommandType { kUp, kDown, kLeft, kRight, kEndTurn, kArea, kRanged, kHeal, kTeleport, kView, kSave, kLoad, kMenu, kInvalid, kEndOfInput };
struct Command {
	CommandType type;
	Position target{};
};
#endif
