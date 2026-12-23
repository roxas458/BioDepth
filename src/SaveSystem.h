#pragma once
#include "Pickups.h"
#include <array>
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <cmath>
namespace SaveSystem {
using Enemies=std::array<std::vector<Enemy>,3>;
using Items=std::array<std::vector<Pickup>,3>;
inline bool Vec(std::istream& f,Vector3& v){return bool(f>>v.x>>v.y>>v.z)&&std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z)&&std::abs(v.x)<30&&std::abs(v.z)<30&&v.y>=0&&v.y<7;}
inline void Vec(std::ostream& f,Vector3 v){f<<v.x<<' '<<v.y<<' '<<v.z<<' ';}
inline void WritePlayer(std::ostream& f,const Player& p){
 Vec(f,p.position);f<<p.yaw<<' '<<p.pitch<<' '<<p.health<<' '<<p.eve<<' '<<p.ammo<<' '<<p.reserve<<' '<<int(p.plasmid)<<' '<<int(p.inventory.equipped)<<' '<<p.inventory.shells<<' '<<p.inventory.shellReserve<<' '<<p.inventory.medkits<<' '<<p.inventory.eveInjectors<<'\n';
}
inline bool ReadPlayer(std::istream& f,Player& p){
 int plasmid,weapon;if(!Vec(f,p.position)||!(f>>p.yaw>>p.pitch>>p.health>>p.eve>>p.ammo>>p.reserve>>plasmid>>weapon>>p.inventory.shells>>p.inventory.shellReserve>>p.inventory.medkits>>p.inventory.eveInjectors))return false;
 auto count=[](int n){return n>=0&&n<=100000;};
 if(!std::isfinite(p.yaw)||!std::isfinite(p.pitch)||std::abs(p.pitch)>1.5f||!(p.health>=0&&p.health<=100&&p.eve>=0&&p.eve<=100)||p.ammo<0||p.ammo>6||p.inventory.shells<0||p.inventory.shells>4||!count(p.reserve)||!count(p.inventory.shellReserve)||!count(p.inventory.medkits)||!count(p.inventory.eveInjectors)||plasmid<0||plasmid>1||weapon<0||weapon>2)return false;
 p.plasmid=static_cast<PlasmidType>(plasmid);p.inventory.equipped=static_cast<Weapon>(weapon);p.camera.position=p.position;p.camera.target=Vector3Add(p.position,p.Forward());return true;
}
inline bool Save(const char* path,const World& world,const Player& a,const Player& b,const StoryState& s,const Enemies& enemies,const Items& items,bool split){
 std::string temp=std::string(path)+".tmp";std::ofstream f(temp,std::ios::trunc);if(!f)return false;
 f<<std::setprecision(9)<<"BIODEPTH 1\n"<<int(world.currentLocation)<<' '<<split<<' '<<s.chapter<<' '<<s.partnerAwakened<<' '<<s.labUnlocked<<' '<<s.enemiesDefeated<<' '<<std::quoted(s.objective)<<'\n';
 WritePlayer(f,a);WritePlayer(f,b);
 for(size_t i=0;i<3;++i){f<<enemies[i].size()<<' '<<items[i].size()<<'\n';for(const auto& e:enemies[i]){Vec(f,e.position);f<<e.health<<' '<<int(e.type)<<' '<<e.looted<<'\n';}for(const auto& p:items[i]){Vec(f,p.position);f<<int(p.type)<<' '<<p.collected<<'\n';}}
 f<<"END\n";f.close();if(!f)return false;
 std::error_code ec;std::filesystem::rename(temp,path,ec);return !ec;
}
inline bool Load(const char* path,World& world,Player& a,Player& b,StoryState& s,Enemies& enemies,Items& items,bool& split){
 std::error_code ec;auto size=std::filesystem::file_size(path,ec);if(ec||size>65536)return false;
 std::ifstream f(path);std::string magic,end;int version,loc;bool coop;StoryState ns;Player na,nb;Enemies ne;Items ni;
 if(!(f>>magic>>version>>loc>>coop>>ns.chapter>>ns.partnerAwakened>>ns.labUnlocked>>ns.enemiesDefeated>>std::quoted(ns.objective))||magic!="BIODEPTH"||version!=1||loc<0||loc>2||ns.chapter<1||ns.chapter>2||ns.enemiesDefeated<0||ns.enemiesDefeated>1000||ns.objective.size()>512||(coop&&!ns.partnerAwakened))return false;
 if(!ReadPlayer(f,na)||!ReadPlayer(f,nb))return false;
 for(size_t i=0;i<3;++i){size_t n,m;if(!(f>>n>>m)||n!=enemies[i].size()||m!=items[i].size())return false;
 for(size_t j=0;j<n;++j){Enemy e{};int type;if(!Vec(f,e.position)||!(f>>e.health>>type>>e.looted)||!std::isfinite(e.health)||e.health< -100||e.health>100||type<0||type>2)return false;e.type=static_cast<EnemyType>(type);ne[i].push_back(e);}
 for(size_t j=0;j<m;++j){Pickup p{};int type;if(!Vec(f,p.position)||!(f>>type>>p.collected)||type<0||type>2)return false;p.type=static_cast<PickupType>(type);ni[i].push_back(p);}}
 if(!(f>>end)||end!="END")return false;f>>std::ws;if(!f.eof())return false;
 World nw;nw.LoadLocation(static_cast<LocationId>(loc));if(nw.CheckCollision(na.position,.4f)||(ns.partnerAwakened&&nw.CheckCollision(nb.position,.4f)))return false;
 if(ns.labUnlocked)for(auto& p:nw.portals)if(p.targetLocation==LocationId::PLASMID_LAB)p.locked=false;
 world=std::move(nw);a=na;b=nb;s=ns;s.subtitle="Game loaded.";s.subtitleTimer=4;enemies=std::move(ne);items=std::move(ni);split=coop;return true;
}
}
