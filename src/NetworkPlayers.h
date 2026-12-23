#pragma once
#include "Network.h"
#include "Entities.h"
#include "raymath.h"
#include <cmath>
#include <cstring>
namespace Net {
inline void Float(std::vector<uint8_t>& b,float v){uint32_t u;static_assert(sizeof(v)==sizeof(u));std::memcpy(&u,&v,4);Put32(b,u);}
inline float ReadFloat(const uint8_t* b){uint32_t u=Get32(b);float v;std::memcpy(&v,&u,4);return v;}
inline void MoveRemote(Player& p,const Input& i,const World& w,float dt,std::vector<Projectile>& shots){
 if(p.health<=0)return;
 p.yaw=i.yaw/4096.f;p.pitch=Clamp(i.pitch/4096.f,-1.45f,1.45f);
 float f=float(bool(i.buttons&1))-float(bool(i.buttons&2)),s=float(bool(i.buttons&8))-float(bool(i.buttons&4));
 Vector3 d{std::sin(p.yaw)*f-std::cos(p.yaw)*s,0,std::cos(p.yaw)*f+std::sin(p.yaw)*s};
 auto old=p.position;if(Vector3Length(d)>.01f)p.position=w.ResolveCollision(p.position,Vector3Add(p.position,Vector3Scale(Vector3Normalize(d),5*dt)),.4f);
 p.walkPhase+=Vector3Distance(old,p.position)*5;p.walkBlend=Vector3Distance(old,p.position)>.001f?1:0;
 if((i.buttons&16)&&p.grounded){p.velocityY=6.2f;p.grounded=false;}
 p.velocityY-=16*dt;p.position.y+=p.velocityY*dt;if(p.position.y<=1.7f){p.position.y=1.7f;p.velocityY=0;p.grounded=true;}
 p.inventory.Tick(dt);p.cooldown=std::max(0.f,p.cooldown-dt);p.plasmidCooldown=std::max(0.f,p.plasmidCooldown-dt);p.eve=std::min(100.f,p.eve+dt*4);
 if(i.buttons&256)p.inventory.equipped=Weapon::Wrench;else if(i.buttons&512)p.inventory.equipped=Weapon::Revolver;else if(i.buttons&1024)p.inventory.equipped=Weapon::Shotgun;
 if((i.buttons&128)&&p.inventory.reloadAnimation<=0){int n=0;if(p.inventory.equipped==Weapon::Revolver){n=std::min(6-p.ammo,p.reserve);p.ammo+=n;p.reserve-=n;}else if(p.inventory.equipped==Weapon::Shotgun){n=std::min(4-p.inventory.shells,p.inventory.shellReserve);p.inventory.shells+=n;p.inventory.shellReserve-=n;}if(n>0)p.inventory.reloadAnimation=.65f;}
 auto dir=p.Forward();auto origin=Vector3Add(p.position,Vector3Scale(dir,.55f));
 if((i.buttons&32)&&p.cooldown<=0&&p.inventory.reloadAnimation<=0){
 if(p.inventory.equipped==Weapon::Wrench){p.cooldown=.55f;p.inventory.recoil=1;shots.push_back({origin,Vector3Scale(dir,12),GRAY,45,.1f,false,true});}
 else if(p.inventory.equipped==Weapon::Revolver&&p.ammo>0){--p.ammo;p.cooldown=.35f;p.inventory.recoil=1;shots.push_back({origin,Vector3Scale(dir,35),YELLOW,30,1.5f,false,true});}
 else if(p.inventory.equipped==Weapon::Shotgun&&p.inventory.shells>0){--p.inventory.shells;p.cooldown=.85f;p.inventory.recoil=1;auto r=Vector3Normalize(Vector3CrossProduct(dir,{0,1,0}));auto u=Vector3CrossProduct(r,dir);for(int x=-1;x<=1;++x)for(int y=-1;y<=1;++y){auto d=Vector3Normalize(Vector3Add(dir,Vector3Add(Vector3Scale(r,x*.055f),Vector3Scale(u,y*.055f))));shots.push_back({origin,Vector3Scale(d,32),ORANGE,10,.65f,false,true});}}
 }
 if((i.buttons&64)&&p.plasmidCooldown<=0&&p.eve>=20){p.eve-=20;p.plasmidCooldown=.7f;bool electric=p.plasmid==PlasmidType::ELECTRO_BOLT;shots.push_back({origin,Vector3Scale(dir,24),electric?SKYBLUE:ORANGE,electric?15.f:35.f,1.8f,electric,true});}
 p.camera.position=p.position;p.camera.target=Vector3Add(p.position,p.Forward());
}
inline std::vector<uint8_t> Snapshot(const World& w,const Player& a,const Player& b){
 std::vector<uint8_t> out{Version,uint8_t(Kind::Snapshot),uint8_t(w.currentLocation)};
 for(const Player* p:{&a,&b})for(float v:{p->position.x,p->position.y,p->position.z,p->yaw,p->pitch,p->health,p->walkPhase,p->walkBlend,p->eve,float(p->ammo),float(p->reserve),float(p->inventory.shells),float(p->inventory.shellReserve),float(p->inventory.medkits),float(p->inventory.eveInjectors),float(p->inventory.equipped),p->inventory.recoil,p->inventory.reloadAnimation})Float(out,v);
 return out;
}
inline bool ApplySnapshot(const uint8_t* b,size_t n,World& w,Player& a,Player& c){
 if(n!=147||b[0]!=Version||b[1]!=uint8_t(Kind::Snapshot)||b[2]>2)return false;
 float v[36];for(int i=0;i<36;++i){v[i]=ReadFloat(b+3+4*i);if(!std::isfinite(v[i])||std::abs(v[i])>1000000)return false;}
 for(int j:{0,18})if(std::abs(v[j])>30||v[j+1]<0||v[j+1]>10||std::abs(v[j+2])>30||std::abs(v[j+4])>1.5f||v[j+5]<0||v[j+5]>100)return false;
 for(int j:{0,18}){if(v[j+8]<0||v[j+8]>100||v[j+9]<0||v[j+9]>6||v[j+12]<0||v[j+12]>100000||v[j+15]<0||v[j+15]>2)return false;for(int k=9;k<=15;++k)if(v[j+k]<0||v[j+k]>100000||std::floor(v[j+k])!=v[j+k])return false;}
 if(w.currentLocation!=static_cast<LocationId>(b[2]))w.LoadLocation(static_cast<LocationId>(b[2]));
 int j=0;for(Player* p:{&a,&c}){p->position={v[j],v[j+1],v[j+2]};p->yaw=v[j+3];p->pitch=v[j+4];p->health=v[j+5];p->walkPhase=v[j+6];p->walkBlend=v[j+7];p->camera.position=p->position;p->camera.target=Vector3Add(p->position,p->Forward());p->eve=v[j+8];p->ammo=int(v[j+9]);p->reserve=int(v[j+10]);p->inventory.shells=int(v[j+11]);p->inventory.shellReserve=int(v[j+12]);p->inventory.medkits=int(v[j+13]);p->inventory.eveInjectors=int(v[j+14]);p->inventory.equipped=static_cast<Weapon>(int(v[j+15]));p->inventory.recoil=v[j+16];p->inventory.reloadAnimation=v[j+17];j+=18;}return true;
}
}
