#pragma once
#include "World.h"
#include "Inventory.h"
class Player {
public:
 Vector3 position{0,1.7f,-4};
 float yaw=0,pitch=0,velocityY=0,health=100,eve=100,cooldown=0,plasmidCooldown=0;
 int ammo=6,reserve=36;
 Inventory inventory;
 float mouseSensitivity=.0025f;
 bool grounded=true;
 float walkPhase=0,walkBlend=0;
 PlasmidType plasmid=PlasmidType::ELECTRO_BOLT;
 Camera3D camera{};
 Player();
 Vector3 Forward() const;
 void Update(float dt,const World& world,std::vector<Projectile>& shots,bool second=false);
 void DrawModel() const;
 void DrawArms() const;
};
enum class EnemyType { Melee, Ranged, Heavy };
struct Enemy {
 Vector3 position;
 float health=60,stun=0,cooldown=0;
 EnemyType type=EnemyType::Melee;
 bool alerted=false,looted=false;
 float memory=0,walkPhase=0,deathTime=0,attackPose=0,hitPose=0,previousHealth=60;
 Vector3 lastKnown{};
 bool Alive() const {return health>0;}
 void Update(float dt,const World& world,Player& first,Player* second,std::vector<Projectile>& shots);
 void Draw() const;
};
void UpdateCompanion(Player& partner,const Player& leader,const World& world,const std::vector<Enemy>& enemies,std::vector<Projectile>& shots,float dt);
