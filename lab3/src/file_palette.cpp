#include "file_palette.h"
#include <fstream>
#include <array>
FilePalette::FilePalette(const std::string& path) {
	std::ifstream in(path);
	Palette candidate; std::array<std::array<bool,7>,4> seen{};
	const std::array<std::string,7> names={"player","enemy","friend","factory","wall","empty","status"};
	try {
		for(int i=0;i<28;++i) {
			int mode,color; std::string name,symbol;
			if(!(in>>mode>>name>>symbol>>color) || mode<0 || mode>=4 || symbol.size()!=1) return;
			int kind=0; while(kind<7 && names[kind]!=name) ++kind;
			if(kind==7 || seen[mode][kind]) return;
			seen[mode][kind]=true; candidate.Set(mode,static_cast<CellKind>(kind),symbol[0],color);
		}
		std::string extra; if(in>>extra) return;
	} catch(const std::exception&) { return; }
	palette_=candidate; valid_=true;
}
