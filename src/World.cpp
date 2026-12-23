#include "World.h"
#include "raymath.h"
World::World(){LoadLocation(LocationId::ATRIUM);}
void World::LoadLocation(LocationId loc){
 currentLocation=loc; walls.clear(); portals.clear();
 float s=loc==LocationId::ATRIUM?12:loc==LocationId::MEDICAL_BAY?10:11;
 auto wall=[&](Vector3 a,Vector3 b,Color c,bool glass=false){walls.push_back({{a,b},c,glass});};
 wall({-s,0,-s-.5f},{s,6,-s},DARKGRAY);
 wall({-s,0,s},{s,6,s+.5f},DARKGRAY);
 wall({-s-.5f,0,-s},{-s,6,s},Color{40,140,170,110},true);
 wall({s,0,-s},{s+.5f,6,s},Color{40,140,170,110},true);
 if(loc==LocationId::ATRIUM){
 for(float x:{-5.f,4.f})for(float z:{-5.f,4.f})wall({x,0,z},{x+1,6,z+1},GOLD);
 portals.push_back({{0,1.5f,11},LocationId::MEDICAL_BAY,{0,1.7f,-7},"Medical Bay [E]",false});
 portals.push_back({{10.5f,1.5f,0},LocationId::PLASMID_LAB,{-8,1.7f,0},"Plasmid Lab [E]",true});
 }else if(loc==LocationId::MEDICAL_BAY){
 wall({-6,0,-2},{-1.5f,3,-1.5f},GRAY);
 wall({1.5f,0,2},{6,3,2.5f},GRAY);
 portals.push_back({{0,1.5f,-9},LocationId::ATRIUM,{0,1.7f,8},"Atrium [E]",false});
 }else{
 wall({-1.5f,0,-1.5f},{1.5f,5.5f,1.5f},SKYBLUE,true);
 portals.push_back({{-10,1.5f,0},LocationId::ATRIUM,{7,1.7f,0},"Atrium [E]",false});
 }
}
void World::Draw() const{
 DrawPlane({0,0,0},{30,30},Color{25,30,35,255});
 DrawCube({0,6.1f,0},30,.2f,30,Color{15,22,28,255});
 DrawSphere({-18,3,-4},1.2f,SKYBLUE);
 DrawSphere({18,4,5},1.5f,SKYBLUE);
 if(currentLocation==LocationId::ATRIUM){DrawSphere(bathyspherePos,1.4f,GOLD);DrawSphereWires(bathyspherePos,1.45f,10,10,BROWN);}
 for(const auto& w:walls){auto s=Vector3Subtract(w.box.max,w.box.min);auto c=Vector3Add(w.box.min,Vector3Scale(s,.5f));DrawCubeV(c,s,w.color);if(!w.isGlass)DrawCubeWiresV(c,s,BLACK);}
 for(const auto& p:portals){auto c=p.locked?RED:GREEN;DrawCube(p.position,1.6f,2.8f,.3f,Fade(c,.45f));}
}
bool World::CheckCollision(Vector3 p,float r) const{
 BoundingBox b{{p.x-r,.1f,p.z-r},{p.x+r,1.8f,p.z+r}};
 for(const auto& w:walls)if(CheckCollisionBoxes(b,w.box))return true;
 return false;
}
bool World::CheckProjectileCollision(Vector3 p,float r) const{
 if(p.y<0||p.y>6)return true;
 for(const auto& w:walls)if(CheckCollisionBoxSphere(w.box,p,r))return true;
 return false;
}
Vector3 World::ResolveCollision(Vector3 a,Vector3 b,float r) const{
 Vector3 x{b.x,a.y,a.z};if(!CheckCollision(x,r))a.x=b.x;
 Vector3 z{a.x,a.y,b.z};if(!CheckCollision(z,r))a.z=b.z;
 return a;
}
