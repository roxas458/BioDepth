#pragma once
#include "World.h"
#include <cmath>
inline void DrawAtmosphere(const World& world,float time){
 float s=world.currentLocation==LocationId::ATRIUM?12:world.currentLocation==LocationId::MEDICAL_BAY?10:11;
 Color brass{155,112,54,255},trim{70,49,32,255};
 for(int side:{-1,1}){
 float x=side*(s-.15f);
 for(int z=-8;z<=8;z+=4){
 DrawCube({x,3,float(z)},.24f,6,.22f,brass);
 DrawCube({x,5.6f,float(z)},.45f,.18f,.65f,trim);
 DrawCube({x,1.1f,float(z)},.12f,.4f,.42f,Color{255,192,105,255});
 }
 for(float y:{.25f,2.7f,5.7f})DrawCube({x,y,0},.18f,.13f,s*2,brass);
 for(int i=0;i<32;++i){
 float z=std::fmod(i*1.73f+time*.35f,24.f)-12;
 float y=std::fmod(i*.81f+time*(.25f+.04f*(i%4)),8.f);
 DrawSphere({side*(s+2.f+(i%5)*.4f),y,z},.035f+.015f*(i%3),Fade(SKYBLUE,.4f));
 }
 for(int i=0;i<7;++i){
 float z=std::fmod(time*(.7f+i*.06f)+i*4.f,30.f)-15;
 float y=2.5f+std::sin(time*.6f+i)*1.3f;
 Vector3 p{side*(s+3.f+i*.35f),y,z};
 DrawSphere(p,.15f,Color{36,87,105,255});
 DrawTriangle3D({p.x,p.y,p.z-.1f},{p.x,p.y+.13f,p.z-.35f},{p.x,p.y-.13f,p.z-.35f},Color{36,87,105,255});
 }
 }
 for(int i=-2;i<=2;++i){
 float z=i*3.5f;
 DrawCube({0,5.8f,z},2.4f,.15f,.45f,trim);
 DrawCube({0,5.68f,z},1.8f,.08f,.23f,Color{245,205,135,255});
 }
 for(const auto& p:world.portals){
 Color c=p.locked?MAROON:Color{60,180,145,255};
 DrawCube({p.position.x,p.position.y+1.5f,p.position.z},1.9f,.22f,.45f,brass);
 DrawCube({p.position.x,p.position.y+1.65f,p.position.z},.4f,.1f,.3f,c);
 }
}
