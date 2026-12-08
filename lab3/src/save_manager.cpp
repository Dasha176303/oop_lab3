#include "save_manager.h"
#include <fstream>
#include <stdexcept>
#include <cstdio>
#include <array>
void SaveManager::Save(const std::string& path,const std::string& mode,int index,const Level& level) const {
	if(level.get_state()!=LevelState::kRunning) throw std::runtime_error("cannot save completed level");
	const std::string temp=path+".tmp";
	std::ofstream out(temp);
	if(!out) throw std::runtime_error("cannot write save");
	const Field& field=level.get_field();
	out << "ROBOT_GAME_4 " << mode << ' ' << index << ' ' << level.get_turn() << ' '
		<< field.get_width() << ' ' << field.get_height() << ' '
		<< level.get_rules().get_difficulty() << ' ' << level.get_ability_used() << '\n';
	const auto& modifiers = level.get_rules().get_modifiers();
	out << modifiers.size();
	for (GameRules::Modifier modifier : modifiers) out << ' ' << static_cast<int>(modifier);
	out << '\n';
	for(int y=0;y<field.get_height();++y) for(int x=0;x<field.get_width();++x) {
		const Cell& cell=field.GetCell(x,y);
		out<<cell.get_is_passable()<<' '<<cell.get_statuses().size();
		for(StatusType type:cell.get_statuses()) out<<' '<<static_cast<int>(type);
		out<<'\n';
	}
	out<<level.get_factories().size()<<'\n';
	for(const Factory& f:level.get_factories()) out<<f.get_x()<<' '<<f.get_y()<<' '<<f.get_period()<<' '<<f.get_counter()<<'\n';
	out<<level.get_robots().size()<<'\n';
	for(const Robot& r:level.get_robots()) {
		const RobotState& s=r.get_state();
		out<<static_cast<int>(s.team)<<' '<<s.position.x<<' '<<s.position.y<<' '<<s.home.x<<' '<<s.home.y<<' '
			 <<s.health<<' '<<s.max_health<<' '<<s.attack<<' '<<s.energy<<' '<<s.max_energy<<' '
			 <<s.experience<<' '<<s.rank<<' '<<s.next_rank<<' '<<s.pending;
		for(int a:s.abilities) out<<' '<<a;
		const auto statuses=r.get_statuses().Snapshot(); out<<' '<<statuses.size();
		for(const StatusState& status:statuses) out<<' '<<static_cast<int>(status.type)<<' '<<status.value<<' '<<status.fresh;
		out<<'\n';
	}
	out<<"END\n"; out.close();
	if (!out) { std::remove(temp.c_str()); throw std::runtime_error("cannot write save"); }
	if (std::rename(temp.c_str(), path.c_str()) != 0) { std::remove(temp.c_str()); throw std::runtime_error("cannot finish save"); }
}
SavedGame SaveManager::Load(const std::string& path) const {
	std::ifstream in(path);
	std::string magic,mode; int index=0,turn=0,w=0,h=0;
	int difficulty=0, used=0;
	if(!(in>>magic>>mode>>index>>turn>>w>>h>>difficulty>>used) || magic!="ROBOT_GAME_4" ||
		(used!=0 && used!=1) ||
		(mode!="fixed" && mode!="random" && mode!="endless") || index<0) throw std::runtime_error("invalid save header");
	int modifier_count;
	if (!(in >> modifier_count) || modifier_count < 0 || modifier_count > 2)
		throw std::runtime_error("invalid modifier count");
	std::vector<GameRules::Modifier> modifiers;
	for (int i = 0; i < modifier_count; ++i) {
		int modifier;
		if (!(in >> modifier) || modifier < 0 || modifier > 3)
			throw std::runtime_error("invalid modifier");
		modifiers.push_back(static_cast<GameRules::Modifier>(modifier));
	}
	const GameRules rules(difficulty, modifiers);
	Level candidate(w,h,turn,rules);
	candidate.RestoreAbilityUsed(used != 0);
	candidate.Seed(std::random_device{}());
	for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
		int pass=0,count=0;
		if(!(in>>pass>>count) || (pass!=0 && pass!=1) || count<0 || count>2 || (!pass && count)) throw std::runtime_error("invalid cell");
		if(!pass) candidate.SetWall({x,y});
		for(int i=0;i<count;++i) { int type=-1; if(!(in>>type) || type<0 || type>3) throw std::runtime_error("invalid cell status"); candidate.AddCellStatus({x,y},static_cast<StatusType>(type)); }
	}
	int count=0;
	if(!(in>>count) || count<0 || count>w*h/4) throw std::runtime_error("invalid factory count");
	for(int i=0;i<count;++i) { int x,y,period,counter; if(!(in>>x>>y>>period>>counter) || x<0 || y<0 || x>=w-1 || y>=h-1 || period<1 || period>1000000) throw std::runtime_error("invalid factory"); candidate.RestoreFactory(Factory(x,y,period,counter)); }
	if(!(in>>count) || count<2 || count>w*h) throw std::runtime_error("invalid robot count");
	int players=0;
	for(int i=0;i<count;++i) {
		RobotState s; int team=-1;
		if(!(in>>team>>s.position.x>>s.position.y>>s.home.x>>s.home.y>>s.health>>s.max_health>>s.attack>>s.energy>>s.max_energy>>s.experience>>s.rank>>s.next_rank>>s.pending) || team<0 || team>2) throw std::runtime_error("invalid robot");
		s.team=static_cast<RobotTeam>(team); if(s.team==RobotTeam::kPlayer) ++players;
		int learned = 0;
		for (int& a : s.abilities) {
			if (!(in >> a) || a < 0 || a > 10000) throw std::runtime_error("invalid ability");
			learned += a;
		}
		const bool no_upgrades = rules.Has(GameRules::kNoUpgrades);
		bool player_progress_valid = learned > 0 && static_cast<long long>(learned) + s.pending == s.rank;
		if (no_upgrades && s.team == RobotTeam::kPlayer) {
			for (int a : s.abilities) if (a > 1) throw std::runtime_error("upgraded ability forbidden");
			if (learned == 4) player_progress_valid = s.pending == 0 && s.rank >= 4;
		}
		if (s.abilities[3] > 10 || (s.team == RobotTeam::kPlayer && !player_progress_valid) ||
				(s.team == RobotTeam::kEnemy && (learned != 1 || s.abilities[0] || s.abilities[1])) ||
				(s.team == RobotTeam::kFriendly && learned != 0))
			throw std::runtime_error("inconsistent learned abilities");
		Robot& r=candidate.AddRobot(s);
		int statuses=0; if(!(in>>statuses) || statuses<0 || statuses>4) throw std::runtime_error("invalid status count");
		std::array<bool,4> seen{};
		for(int j=0;j<statuses;++j) { int type,value,fresh; if(!(in>>type>>value>>fresh) || type<0 || type>3 || seen[type] || (fresh!=0 && fresh!=1)) throw std::runtime_error("invalid status"); seen[type]=true; r.AddStatus({static_cast<StatusType>(type),value,fresh!=0}); }
	}
	std::string end,extra;
	if(players!=1 || !(in>>end) || end!="END" || (in>>extra)) throw std::runtime_error("invalid end of save");
	candidate.CheckWin(); if(candidate.get_state()!=LevelState::kRunning) throw std::runtime_error("completed level in save");
	return {mode,index,std::move(candidate)};
}
