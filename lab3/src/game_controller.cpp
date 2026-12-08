#include "game_controller.h"
#include <iostream>
#include <exception>
GameController::GameController():input_("controls.txt"),standard_(Palette()),file_palette_("visual.txt"),custom_(file_palette_) {}
void GameController::Draw(const Level& level) const { if(custom_view_) custom_.Draw(level); else standard_.Draw(level); }
void GameController::NextView() { if(custom_view_) custom_.NextMode(); else standard_.NextMode(); }
bool GameController::ReadAbility(AbilityType& ability) const {
	std::cout<<"Ability: 1=Area 2=Ranged 3=Heal 4=Teleport (0=cancel): ";
	int number;
	if (!input_.ReadNumber(number) || number < 1 || number > 4) return false;
	ability = static_cast<AbilityType>(number - 1);
	return true;
}
std::optional<SavedGame> GameController::ReadSaved() const {
	try {
		SavedGame saved=saves_.Load("save.txt");
		if (saved.mode == "fixed" && (!fixed_levels_ || !fixed_levels_->HasLevel(saved.index)))
			throw std::runtime_error("saved fixed level does not exist");
		if (saved.mode == "random" && !FiniteRandomLevels().HasLevel(saved.index))
			throw std::runtime_error("saved random level does not exist");
		std::cout<<"Save loaded.\n";
		return std::optional<SavedGame>(std::move(saved));
	} catch(const std::exception& e) { std::cout<<"Load failed: "<<e.what()<<". Current game unchanged.\n"; return std::nullopt; }
}
template<class Source>
std::optional<SavedGame> GameController::Play(Game<Source>& game,const std::string& mode) {
	while(!game.IsOver() && !exit_) {
		std::cout<<"\nLevel "<<static_cast<long long>(game.get_index()) + 1<<" ("<<mode<<")\n"; Draw(game.get_level());
		const GameRules& rules = game.get_level().get_rules();
		const char* names[] = {"Easy", "Normal", "Hard"};
		std::cout << "Difficulty: " << names[rules.get_difficulty() - 1] << "\n";
		if (rules.Has(GameRules::kOneAbility)) std::cout << "- One ability per turn" << (game.get_level().get_ability_used() ? " (used)" : "") << '\n';
		if (rules.Has(GameRules::kRandomStatus)) std::cout << "- Random status each turn\n";
		if (rules.Has(GameRules::kKeepStatuses)) std::cout << "- Keep statuses between levels\n";
		if (rules.Has(GameRules::kNoUpgrades)) std::cout << "- No ability upgrades (new abilities allowed)\n";
		const bool upgrade=game.get_level().get_player().get_state().pending>0;
		if(upgrade) std::cout<<"Rank upgrade pending: choose an ability with its key, or save/load/menu.\n";
		std::cout<<input_.Help()<<"\nCommand: "; Command command=input_.ReadCommand(upgrade);
		switch(command.type) {
			case CommandType::kEndOfInput: exit_=true; return std::nullopt;
			case CommandType::kMenu: return std::nullopt;
			case CommandType::kView: NextView(); continue;
			case CommandType::kSave:
				try { saves_.Save("save.txt",mode,game.get_index(),game.get_level()); std::cout<<"Saved.\n"; }
				catch(const std::exception& e) { std::cout<<"Save failed: "<<e.what()<<'\n'; }
				continue;
			case CommandType::kLoad: { auto loaded=ReadSaved(); if(loaded) return loaded; continue; }
			case CommandType::kInvalid: std::cout<<"Invalid command.\n"; continue;
			default: break;
		}
		if(upgrade) {
			const int i=static_cast<int>(command.type)-static_cast<int>(CommandType::kArea);
			if(i<0 || i>=4 || !game.ChooseUpgrade(static_cast<AbilityType>(i))) std::cout<<"Choose an available upgrade.\n";
			continue;
		}
		const int before=game.get_index();
		if(!game.Execute(command)) std::cout<<"Action not performed.\n";
		if (game.get_index()!=before) std::cout << "Next level. Player progress retained; energy reset.\n";
	}
	if(!exit_) { Draw(game.get_level()); std::cout<<(game.get_level().get_state()==LevelState::kWon?"YOU WIN\n":"YOU LOSE\n"); }
	return std::nullopt;
}
template<class Source>
std::optional<SavedGame> GameController::Start(Source source,const std::string& mode) {
	AbilityType first;
	if (!ReadAbility(first)) return std::nullopt;
	std::cout << "Difficulty: 1=Easy, 2=Normal, 3=Hard (0=cancel): ";
	int difficulty;
	if (!input_.ReadNumber(difficulty) || difficulty < 1 || difficulty > 3) return std::nullopt;
	std::mt19937 random(std::random_device{}());
	GameRules rules(difficulty, random);
	Game<Source> game(std::move(source), first, rules);
	return Play(game,mode);
}
template<class Source>
std::optional<SavedGame> GameController::Resume(Source source,SavedGame saved) {
	Game<Source> game(std::move(source),saved.index,std::move(saved.level)); return Play(game,saved.mode);
}
void GameController::Run() {
	if(input_.UsedDefaults()) std::cout<<"Invalid controls.txt. Default controls restored.\n";
	std::cout << "Visualization: 1=standard, 2=file: ";
	int view;
	custom_view_ = input_.ReadNumber(view) && view == 2;
	if(custom_view_ && !file_palette_.IsValid()) std::cout<<"Invalid visual.txt. Default style used.\n";
	try { fixed_levels_.emplace("levels.txt"); }
	catch (const std::exception& e) { std::cout << "Fixed levels unavailable: " << e.what() << '\n'; }
	std::optional<SavedGame> pending;
	while(!exit_) {
		try {
			if(pending) {
				SavedGame saved=std::move(*pending); pending.reset();
				if(saved.mode=="fixed") pending=Resume(*fixed_levels_,std::move(saved));
				else if(saved.mode=="random") pending=Resume(FiniteRandomLevels(),std::move(saved));
				else pending=Resume(EndlessLevels(),std::move(saved));
				continue;
			}
			std::cout<<"\n1=Fixed levels 2=Random (3 levels) 3=Endless 4=Load 0=Exit: ";
			int choice;
			if (!input_.ReadNumber(choice)) { if (std::cin.eof()) break; continue; }
			switch(choice) {
				case 0: exit_=true; break;
				case 1:
					if (fixed_levels_) pending = Start(*fixed_levels_, "fixed");
					else std::cout << "Fixed levels unavailable.\n";
					break;
				case 2: pending=Start(FiniteRandomLevels(),"random"); break;
				case 3: pending=Start(EndlessLevels(),"endless"); break;
				case 4: pending=ReadSaved(); break;
				default: std::cout<<"Unknown menu option.\n";
			}
		} catch(const std::exception& e) { std::cout<<"Game error: "<<e.what()<<'\n'; }
	}
}
