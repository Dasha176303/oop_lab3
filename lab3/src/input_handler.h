#ifndef LAB3_INPUT_HANDLER_H_
#define LAB3_INPUT_HANDLER_H_
#include <array>
#include <string>
#include "command.h"
class InputHandler {
 public:
	InputHandler(const std::string& path);
	Command ReadCommand(bool selecting_upgrade = false) const;
	bool ReadNumber(int& number) const;
	bool UsedDefaults() const { return defaults_; }
	std::string Help() const;
 private:
	std::array<std::string,13> keys_;
	bool defaults_=false;
};
#endif
