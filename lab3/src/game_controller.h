#ifndef LAB3_GAME_CONTROLLER_H_
#define LAB3_GAME_CONTROLLER_H_
#include <optional>
#include <string>
#include "game.h"
#include "fixed_levels.h"
#include "random_levels.h"
#include "input_handler.h"
#include "renderer.h"
#include "file_palette.h"
#include "save_manager.h"
class GameController {
 public:
	GameController();
	void Run();
 private:
	template<class Source> std::optional<SavedGame> Play(Game<Source>& game,const std::string& mode);
	template<class Source> std::optional<SavedGame> Start(Source source,const std::string& mode);
	template<class Source> std::optional<SavedGame> Resume(Source source,SavedGame saved);
	std::optional<SavedGame> ReadSaved() const;
	bool ReadAbility(AbilityType& ability) const;
	void Draw(const Level& level) const;
	void NextView();
	InputHandler input_;
	Renderer<Palette> standard_;
	FilePalette file_palette_;
	Renderer<FilePalette> custom_;
	SaveManager saves_;
	std::optional<FixedLevels> fixed_levels_;
	bool custom_view_=false;
	bool exit_=false;
};
#endif
