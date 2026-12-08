#ifndef LAB3_FILE_PALETTE_H_
#define LAB3_FILE_PALETTE_H_
#include "palette.h"
class FilePalette {
 public:
	FilePalette(const std::string& path);
	char Symbol(int mode,CellKind kind) const { return palette_.Symbol(mode,kind); }
	int Color(int mode,CellKind kind) const { return palette_.Color(mode,kind); }
	bool IsValid() const { return valid_; }
 private:
	Palette palette_;
	bool valid_=false;
};
#endif
