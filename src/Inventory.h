#pragma once
#include <algorithm>
enum class Weapon { Wrench, Revolver, Shotgun };
struct Inventory {
 Weapon equipped=Weapon::Revolver;
 int shells=4,shellReserve=16,medkits=2,eveInjectors=2;
 float recoil=0,reloadAnimation=0;
 void Heal(float& health){if(medkits>0&&health>0&&health<100){--medkits;health=std::min(100.f,health+45);}}
 void RestoreEve(float& eve){if(eveInjectors>0&&eve<100){--eveInjectors;eve=std::min(100.f,eve+60);}}
 void Tick(float dt){recoil=std::max(0.f,recoil-dt*5);reloadAnimation=std::max(0.f,reloadAnimation-dt);}
};
