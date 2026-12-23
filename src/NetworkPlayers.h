#pragma once
#include "Network.h"
#include "Entities.h"
#include "raymath.h"
#include <cmath>
#include <cstring>
namespace Net {
inline void Float(std::vector<uint8_t>& b,float v){uint32_t u;static_assert(sizeof(v)==sizeof(u));std::memcpy(&u,&v,4);Put32(b,u);}
inline float ReadFloat(const uint8_t* b){uint32_t u=Get32(b);float v;std::memcpy(&v,&u,4);return v;}
inline void MoveRemote(Player& p,const Input& i,const World& w,float dt){
 if(p.health<=0)return;
 p.yaw=i.yaw/4096.f;p.pitch=Clamp(i.pitch/4096.f,-1.45f,1.45f);
 float f=float(bool(i.buttons&1))-float(bool(i.buttons&2)),s=float(bool(i.buttons&8))-float(bool(i.buttons&4));
 Vector3 d{std::sin(p.yaw)*f-std::cos(p.yaw)*s,0,std::cos(p.yaw)*f+std::sin(p.yaw)*s};
 auto old=p.position;if(Vector3Length(d)>.01f)p.position=w.ResolveCollision(p.position,Vector3Add(p.position,Vector3Scale(Vector3Normalize(d),5*dt)),.4f);
 p.walkPhase+=Vector3Distance(old,p.position)*5;p.walkBlend=Vector3Distance(old,p.position)>.001f?1:0;
 if((i.buttons&16)&&p.grounded){p.velocityY=6.2f;p.grounded=false;}
 p.velocityY-=16*dt;p.position.y+=p.velocityY*dt;if(p.position.y<=1.7f){p.position.y=1.7f;p.velocityY=0;p.grounded=true;}
 p.camera.position=p.position;p.camera.target=Vector3Add(p.position,p.Forward());
}
inline std::vector<uint8_t> Snapshot(const World& w,const Player& a,const Player& b){
 std::vector<uint8_t> out{Version,uint8_t(Kind::Snapshot),uint8_t(w.currentLocation)};
 for(const Player* p:{&a,&b})for(float v:{p->position.x,p->position.y,p->position.z,p->yaw,p->pitch,p->health,p->walkPhase,p->walkBlend})Float(out,v);
 return out;
}
inline bool ApplySnapshot(const uint8_t* b,size_t n,World& w,Player& a,Player& c){
 if(n!=67||b[0]!=Version||b[1]!=uint8_t(Kind::Snapshot)||b[2]>2)return false;
 float v[16];for(int i=0;i<16;++i){v[i]=ReadFloat(b+3+4*i);if(!std::isfinite(v[i])||std::abs(v[i])>1000000)return false;}
 for(int j:{0,8})if(std::abs(v[j])>30||v[j+1]<0||v[j+1]>10||std::abs(v[j+2])>30||std::abs(v[j+4])>1.5f||v[j+5]<0||v[j+5]>100)return false;
 if(w.currentLocation!=static_cast<LocationId>(b[2]))w.LoadLocation(static_cast<LocationId>(b[2]));
 int j=0;for(Player* p:{&a,&c}){p->position={v[j],v[j+1],v[j+2]};p->yaw=v[j+3];p->pitch=v[j+4];p->health=v[j+5];p->walkPhase=v[j+6];p->walkBlend=v[j+7];p->camera.position=p->position;p->camera.target=Vector3Add(p->position,p->Forward());j+=8;}return true;
}
}
