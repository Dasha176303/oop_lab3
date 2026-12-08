#ifndef LAB3_RENDERER_H_
#define LAB3_RENDERER_H_
#include <iostream>
#include <utility>
#include "palette.h"
#include "level.h"
#include "constants.h"
template<class DisplayPalette>
class Renderer {
 public:
	Renderer(DisplayPalette palette):palette_(std::move(palette)) {}
	void NextMode() { mode_=(mode_+1)%4; }
	void Draw(const Level& level) const {
		const char* names[]={"Normal","Enemies","Walls","Status cells"};
		std::cout<<"Turn: "<<level.get_turn()<<"  View: "<<names[mode_]<<'\n';
		const Field& field=level.get_field();
		for(int y=0;y<field.get_height();++y) {
			for(int x=0;x<field.get_width();++x) {
				CellKind kind=KindAt(level,{x,y});
				int color=palette_.Color(mode_,kind);
				if(mode_==3 && field.GetCell(x,y).HasStatuses()) color=palette_.Color(mode_,CellKind::kStatus);
				if(color) std::cout<<"\033["<<color<<'m';
				std::cout<<palette_.Symbol(mode_,kind);
				if(color) std::cout<<"\033[0m";
				std::cout<<' ';
			}
			std::cout<<'\n';
		}
		const Robot& player=level.get_player(); const RobotState& s=player.get_state();
		std::cout<<"Rank: "<<s.rank<<"  HP: "<<s.health<<'/'<<s.max_health<<"  Energy: "<<s.energy<<'/'<<s.max_energy<<"  ATK: "<<s.attack<<"  EXP: "<<s.experience<<'/'<<s.next_rank<<'\n';
		const char* status_names[]={"slow","overload","burn","shield"};
		std::cout<<"Statuses: ";
		for(int i=0;i<4;++i) std::cout<<status_names[i]<<'='<<player.get_statuses().Value(static_cast<StatusType>(i))<<' ';
		std::cout<<"\nAbilities: "; const char* ability_names[]={"Area","Ranged","Heal","Teleport"};
		for(int i=0;i<4;++i) if(s.abilities[i]) std::cout<<i+1<<'='<<ability_names[i]<<"(level "<<s.abilities[i]<<") ";
		std::cout<<"\nPending upgrades: "<<s.pending<<'\n';
	}
 private:
	CellKind KindAt(const Level& level,Position pos) const {
		for(const Factory& f:level.get_factories()) if(pos.x>=f.get_x() && pos.x<f.get_x()+2 && pos.y>=f.get_y() && pos.y<f.get_y()+2) return CellKind::kFactory;
		for(const Robot& r:level.get_robots()) if(r.IsAlive() && r.get_state().position==pos) {
			if(r.IsEnemy()) return CellKind::kEnemy;
			if(r.IsFriend()) return CellKind::kFriend;
			return CellKind::kPlayer;
		}
		const Cell& c=level.get_field().GetCell(pos.x,pos.y);
		if(!c.get_is_passable()) return CellKind::kWall;
		return c.HasStatuses()?CellKind::kStatus:CellKind::kEmpty;
	}
	DisplayPalette palette_;
	int mode_=0;
};
#endif
