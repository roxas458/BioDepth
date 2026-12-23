#include "Entities.h"
#include "ProceduralModels.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
Player::Player(){camera.up={0,1,0};camera.fovy=75;camera.projection=CAMERA_PERSPECTIVE;camera.position=position;camera.target=Vector3Add(position,Forward());}
Vector3 Player::Forward() const{return {std::cos(pitch)*std::sin(yaw),std::sin(pitch),std::cos(pitch)*std::cos(yaw)};}
void Player::Update(float dt,const World& world,std::vector<Projectile>& shots,bool second){
 Vector3 oldPosition=position;inventory.Tick(dt);cooldown=std::max(0.f,cooldown-dt);plasmidCooldown=std::max(0.f,plasmidCooldown-dt);eve=std::min(100.f,eve+dt*4);
 if(health>0){
 int pad=second?0:-1;bool gamepad=pad>=0&&IsGamepadAvailable(pad);
 Vector2 mouse=second?Vector2{0,0}:GetMouseDelta();
 yaw-=mouse.x*mouseSensitivity;pitch-=mouse.y*mouseSensitivity;
 if(gamepad){yaw-=GetGamepadAxisMovement(pad,GAMEPAD_AXIS_RIGHT_X)*2.5f*dt;pitch-=GetGamepadAxisMovement(pad,GAMEPAD_AXIS_RIGHT_Y)*2.5f*dt;}
 else if(second){yaw+=(IsKeyDown(KEY_LEFT)-IsKeyDown(KEY_RIGHT))*2.2f*dt;}
 pitch=Clamp(pitch,-1.45f,1.45f);
 float f=second?float(IsKeyDown(KEY_UP)-IsKeyDown(KEY_DOWN)):float(IsKeyDown(KEY_W)-IsKeyDown(KEY_S));
 float s=second?0.f:float(IsKeyDown(KEY_D)-IsKeyDown(KEY_A));
 if(gamepad){f=-GetGamepadAxisMovement(pad,GAMEPAD_AXIS_LEFT_Y);s=GetGamepadAxisMovement(pad,GAMEPAD_AXIS_LEFT_X);}
 Vector3 move=Vector3Add(Vector3Scale({std::sin(yaw),0,std::cos(yaw)},f),Vector3Scale({-std::cos(yaw),0,std::sin(yaw)},s));
 if(Vector3Length(move)>.15f)position=world.ResolveCollision(position,Vector3Add(position,Vector3Scale(Vector3Normalize(move),dt*5)),.4f);
 bool jump=gamepad?IsGamepadButtonPressed(pad,GAMEPAD_BUTTON_RIGHT_FACE_DOWN):IsKeyPressed(second?KEY_RIGHT_SHIFT:KEY_SPACE);
 if(jump&&grounded){velocityY=6.2f;grounded=false;}
 bool reload=gamepad?IsGamepadButtonPressed(pad,GAMEPAD_BUTTON_RIGHT_FACE_LEFT):IsKeyPressed(second?KEY_KP_0:KEY_R);
 if(!second){if(IsKeyPressed(KEY_ONE))inventory.equipped=Weapon::Wrench;if(IsKeyPressed(KEY_TWO))inventory.equipped=Weapon::Revolver;if(IsKeyPressed(KEY_THREE))inventory.equipped=Weapon::Shotgun;}
 else if(gamepad?IsGamepadButtonPressed(pad,GAMEPAD_BUTTON_RIGHT_FACE_UP):IsKeyPressed(KEY_KP_2))inventory.equipped=static_cast<Weapon>((static_cast<int>(inventory.equipped)+1)%3);
 if(gamepad?IsGamepadButtonPressed(pad,GAMEPAD_BUTTON_LEFT_FACE_UP):IsKeyPressed(second?KEY_KP_4:KEY_H))inventory.Heal(health);
 if(gamepad?IsGamepadButtonPressed(pad,GAMEPAD_BUTTON_LEFT_FACE_DOWN):IsKeyPressed(second?KEY_KP_5:KEY_J))inventory.RestoreEve(eve);
 if(reload&&inventory.reloadAnimation<=0){int n=0;if(inventory.equipped==Weapon::Revolver){n=std::min(6-ammo,reserve);ammo+=n;reserve-=n;}else if(inventory.equipped==Weapon::Shotgun){n=std::min(4-inventory.shells,inventory.shellReserve);inventory.shells+=n;inventory.shellReserve-=n;}if(n>0)inventory.reloadAnimation=.65f;}
 if(!second&&IsKeyPressed(KEY_Q))plasmid=plasmid==PlasmidType::ELECTRO_BOLT?PlasmidType::INCINERATE:PlasmidType::ELECTRO_BOLT;
 bool fire=gamepad?IsGamepadButtonDown(pad,GAMEPAD_BUTTON_RIGHT_TRIGGER_2):second?IsKeyDown(KEY_RIGHT_CONTROL):IsMouseButtonDown(MOUSE_BUTTON_LEFT);
 bool cast=gamepad?IsGamepadButtonDown(pad,GAMEPAD_BUTTON_LEFT_TRIGGER_2):second?IsKeyDown(KEY_KP_1):IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
 auto dir=Forward();auto origin=Vector3Add(position,Vector3Scale(dir,.55f));
 if(fire&&cooldown<=0&&inventory.reloadAnimation<=0){
 if(inventory.equipped==Weapon::Wrench){cooldown=.55f;inventory.recoil=1;shots.push_back({origin,Vector3Scale(dir,12),GRAY,45,.10f,false,true});}
 else if(inventory.equipped==Weapon::Revolver&&ammo>0){--ammo;cooldown=.35f;inventory.recoil=1;shots.push_back({origin,Vector3Scale(dir,35),YELLOW,30,1.5f,false,true});}
 else if(inventory.equipped==Weapon::Shotgun&&inventory.shells>0){--inventory.shells;cooldown=.85f;inventory.recoil=1;auto right=Vector3Normalize(Vector3CrossProduct(dir,{0,1,0}));auto up=Vector3CrossProduct(right,dir);for(int i=-1;i<=1;++i)for(int j=-1;j<=1;++j){auto pellet=Vector3Normalize(Vector3Add(dir,Vector3Add(Vector3Scale(right,i*.055f),Vector3Scale(up,j*.055f))));shots.push_back({origin,Vector3Scale(pellet,32),ORANGE,10,.65f,false,true});}}
 }
 if(cast&&plasmidCooldown<=0&&eve>=20){eve-=20;plasmidCooldown=.7f;bool electric=plasmid==PlasmidType::ELECTRO_BOLT;shots.push_back({origin,Vector3Scale(dir,24),electric?SKYBLUE:ORANGE,electric?15.f:35.f,1.8f,electric,true});}
 }
 velocityY-=16*dt;position.y+=velocityY*dt;if(position.y<=1.7f){position.y=1.7f;velocityY=0;grounded=true;}
 float distance=Vector2Distance({oldPosition.x,oldPosition.z},{position.x,position.z});walkPhase+=distance*5;walkBlend=Lerp(walkBlend,grounded&&distance>.001f?1.f:0.f,std::min(1.f,dt*12));
 camera.position=position;camera.target=Vector3Add(position,Forward());
}
void Player::DrawModel() const{Geometry::Humanoid(Vector3Subtract(position,{0,1.7f,0}),yaw,walkBlend>.1f?walkPhase:0,BROWN,BEIGE);}
void Player::DrawArms() const{auto f=Forward();auto r=Vector3Normalize(Vector3CrossProduct(f,{0,1,0}));auto u=Vector3CrossProduct(r,f);auto p=Vector3Add(position,Vector3Scale(f,.65f-inventory.recoil*.13f));p=Vector3Add(p,Vector3Scale(u,-.24f-std::sin(inventory.reloadAnimation/.65f*PI)*.22f+std::sin(walkPhase)*walkBlend*.018f));Geometry::WeaponModel(inventory.equipped,Vector3Add(p,Vector3Scale(r,.28f)),f,r,u);DrawSphere(Vector3Subtract(p,Vector3Scale(r,.28f)),.09f,SKYBLUE);}
void Enemy::Update(float dt,const World& world,Player& first,Player* second,std::vector<Projectile>& shots){
 if(!Alive()){deathTime=std::min(1.f,deathTime+dt*2);return;}Vector3 old=position;attackPose=std::max(0.f,attackPose-dt*3);hitPose=health<previousHealth?1.f:std::max(0.f,hitPose-dt*5);previousHealth=health;cooldown-=dt;if(stun>0){stun-=dt;return;}
 auto eye=Vector3Add(position,{0,1.4f,0});
 auto visible=[&](Vector3 target){auto d=Vector3Subtract(target,eye);float len=Vector3Length(d);if(len>12)return false;auto dir=Vector3Normalize(d);for(float t=.3f;t<len;t+=.2f)if(world.CheckProjectileCollision(Vector3Add(eye,Vector3Scale(dir,t)),.06f))return false;return true;};
 Player* target=nullptr;float best=1000;
 for(Player* p:{&first,second})if(p&&p->health>0){float dist=Vector3Distance(position,p->position);if(dist<best&&(visible(p->position)||(dist<18&&p->inventory.recoil>.7f))){target=p;best=dist;}}
 if(target){alerted=true;memory=6;lastKnown=target->position;}else{memory-=dt;if(memory<=0){alerted=false;return;}}
 Vector3 d=Vector3Subtract(lastKnown,position);d.y=0;float dist=Vector3Length(d);
 bool ranged=type==EnemyType::Ranged;float reach=ranged?7.f:1.3f;
 if(dist>reach||(!target&&dist>.4f)){float speed=type==EnemyType::Heavy?2.f:3.2f;position=world.ResolveCollision(position,Vector3Add(position,Vector3Scale(Vector3Normalize(d),speed*dt)),.4f);}
 else if(target&&cooldown<=0&&visible(target->position)){
 attackPose=1; if(ranged){auto dir=Vector3Normalize(Vector3Subtract(target->position,eye));shots.push_back({Vector3Add(eye,Vector3Scale(dir,.55f)),Vector3Scale(dir,18),RED,10,1.5f,false,false});cooldown=1.5f;}
 else{target->health=std::max(0.f,target->health-(type==EnemyType::Heavy?24.f:12.f));cooldown=1.2f;}
 }
walkPhase+=Vector3Distance(old,position)*6;
}
void Enemy::Draw() const{if(!Alive()){DrawCapsule({position.x-.55f,position.y+.18f,position.z},{position.x+.55f,position.y+.18f,position.z},.19f,8,4,Fade(MAROON,1));return;}Geometry::Humanoid(position,std::atan2(lastKnown.x-position.x,lastKnown.z-position.z),stun<=0?walkPhase:0,hitPose>.2f?RED:stun>0?SKYBLUE:type==EnemyType::Ranged?PURPLE:type==EnemyType::Heavy?DARKBROWN:MAROON,BEIGE,type==EnemyType::Heavy?1.12f:1.f);}
void UpdateCompanion(Player& p,const Player& leader,const World& world,const std::vector<Enemy>& enemies,std::vector<Projectile>& shots,float dt){
 if(p.health<=0)return;p.cooldown-=dt;auto d=Vector3Subtract(leader.position,p.position);d.y=0;
 if(Vector3Length(d)>2.6f){p.yaw=std::atan2(d.x,d.z);p.position=world.ResolveCollision(p.position,Vector3Add(p.position,Vector3Scale(Vector3Normalize(d),4.6f*dt)),.4f);}
 const Enemy* nearest=nullptr;float best=14;
 for(const auto& e:enemies)if(e.Alive()){float dist=Vector3Distance(p.position,e.position);if(dist<best){best=dist;nearest=&e;}}
 if(nearest&&p.cooldown<=0){auto dir=Vector3Normalize(Vector3Subtract(Vector3Add(nearest->position,{0,1,0}),p.position));bool clear=true;for(float t=.5f;t<best;t+=.25f)if(world.CheckProjectileCollision(Vector3Add(p.position,Vector3Scale(dir,t)),.08f)){clear=false;break;}if(clear){p.cooldown=1.1f;p.yaw=std::atan2(dir.x,dir.z);shots.push_back({Vector3Add(p.position,Vector3Scale(dir,.55f)),Vector3Scale(dir,26),GOLD,20,1.5f,false,true});}}
 p.camera.position=p.position;p.camera.target=Vector3Add(p.position,p.Forward());
}
