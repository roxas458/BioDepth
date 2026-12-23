#pragma once
#include "Entities.h"
#include "raymath.h"
enum class PickupType { Medkit, Ammo, Eve };
struct Pickup {
 Vector3 position;
 PickupType type;
 bool collected=false;
 void Draw() const {if(!collected)DrawCube(position,.35f,.35f,.35f,type==PickupType::Medkit?RED:type==PickupType::Ammo?GOLD:SKYBLUE);}
 void Collect(Player& p){if(collected||p.health<=0||Vector3Distance(p.position,position)>1.7f)return;collected=true;switch(type){case PickupType::Medkit:++p.inventory.medkits;break;case PickupType::Ammo:p.reserve+=12;p.inventory.shellReserve+=4;break;case PickupType::Eve:++p.inventory.eveInjectors;break;}}
};
