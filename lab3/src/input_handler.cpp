#include "input_handler.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
namespace {
const std::array<std::string,13> names={"up","down","left","right","end_turn","area","ranged","heal","teleport","view","save","load","menu"};
const std::array<std::string,13> default_keys={"w","s","a","d","e","1","2","3","4","v","p","l","q"};
}
InputHandler::InputHandler(const std::string& path):keys_(default_keys) {
	std::ifstream in(path); std::array<std::string,13> candidate{}; std::set<std::string> used;
	std::string name,key;
	for(std::size_t count=0;count<names.size();++count) {
		if(!(in>>name>>key) || key.size()!=1 || !used.insert(key).second) { defaults_=true; return; }
		std::size_t index=0; while(index<names.size() && names[index]!=name) ++index;
		if(index==names.size() || !candidate[index].empty()) { defaults_=true; return; }
		candidate[index]=key;
	}
	if(in>>name) { defaults_=true; return; }
	keys_=candidate;
}
bool InputHandler::ReadNumber(int& number) const {
	if (std::cin >> number) return true;
	if(!std::cin.eof()) { std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n'); }
	return false;
}
Command InputHandler::ReadCommand(bool selecting_upgrade) const {
	std::string key;
	if(!(std::cin>>key)) return {CommandType::kEndOfInput};
	for(std::size_t i=0;i<keys_.size();++i) if(keys_[i]==key) {
		Command command{static_cast<CommandType>(i)};
		if(!selecting_upgrade && (command.type==CommandType::kRanged || command.type==CommandType::kTeleport)) {
			std::cout<<"Target x y: ";
			int x, y;
			if (!ReadNumber(x) || !ReadNumber(y)) return {CommandType::kInvalid};
			command.target = {x, y};
		}
		return command;
	}
	return {CommandType::kInvalid};
}
std::string InputHandler::Help() const {
	std::string text;
	for(std::size_t i=0;i<keys_.size();++i) text+=keys_[i]+"="+names[i]+" ";
	return text;
}
