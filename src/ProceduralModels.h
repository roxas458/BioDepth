#pragma once
#include "Inventory.h"
#include "Materials.h"
#include "raylib.h"
#include "raymath.h"
#include <cmath>
namespace Geometry {
inline void Rod(Vector3 a,Vector3 b,float radius,Color color){DrawCylinderEx(a,b,radius,radius,10,color);}
inline void WeaponModel(Weapon weapon,Vector3 p,Vector3 f,Vector3 r,Vector3 u){
 auto at=[&](float x,float y,float z){return Vector3Add(p,Vector3Add(Vector3Scale(r,x),Vector3Add(Vector3Scale(u,y),Vector3Scale(f,z))));};
 Color steel=GetSurface(Surface::Steel).tint,brass=GetSurface(Surface::Brass).tint,wood=GetSurface(Surface::Wood).tint;
 if(weapon==Weapon::Wrench){Rod(at(0,-.12f,0),at(0,.23f,.12f),.035f,steel);Rod(at(-.09f,.23f,.12f),at(.09f,.23f,.12f),.045f,steel);for(float x:{-.09f,.09f})Rod(at(x,.23f,.12f),at(x,.33f,.12f),.035f,steel);}
 else{bool shotgun=weapon==Weapon::Shotgun;Rod(at(0,0,-.08f),at(0,0,shotgun?.48f:.23f),shotgun?.047f:.035f,steel);Rod(at(0,-.04f,-.08f),at(0,-.18f,-.16f),.052f,wood);Rod(at(0,-.035f,-.04f),at(0,-.035f,.09f),.065f,brass);if(shotgun)Rod(at(0,-.06f,.12f),at(0,-.06f,.32f),.06f,wood);}
}
inline void Humanoid(Vector3 feet,float yaw,float phase,Color coat,Color skin,float scale=1){
 Vector3 right{std::cos(yaw),0,-std::sin(yaw)},forward{std::sin(yaw),0,std::cos(yaw)};
 auto at=[&](float x,float y,float z){return Vector3Add(feet,Vector3Scale(Vector3Add(Vector3Scale(right,x),Vector3Add({0,y,0},Vector3Scale(forward,z))),scale));};
 Rod(at(0,.72f,0),at(0,1.35f,0),.24f*scale,coat);DrawSphere(at(0,1.58f,0),.19f*scale,skin);
 for(int side:{-1,1}){float swing=std::sin(phase)*.16f*side;Rod(at(side*.13f,.8f,0),at(side*.15f,.12f,swing),.085f*scale,DARKGRAY);Rod(at(side*.28f,1.3f,0),at(side*.33f,.77f,-swing),.075f*scale,coat);DrawSphere(at(side*.33f,.75f,-swing),.08f*scale,skin);}
}
}
