#include "Entities.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
Player::Player(){camera.up={0,1,0};camera.fovy=75;camera.projection=CAMERA_PERSPECTIVE;camera.position=position;camera.target=Vector3Add(position,Forward());}
Vector3 Player::Forward() const{return {std::cos(pitch)*std::sin(yaw),std::sin(pitch),std::cos(pitch)*std::cos(yaw)};}
void Player::Update(float dt,const World& world,std::vector<Projectile>& shots,bool second){
 inventory.Tick(dt);cooldown=std::max(0.f,cooldown-dt);plasmidCooldown=std::max(0.f,plasmidCooldown-dt);eve=std::min(100.f,eve+dt*4);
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
 camera.position=position;camera.target=Vector3Add(position,Forward());
}
void Player::DrawModel() const{DrawCylinder({position.x,position.y-1.7f,position.z},.35f,.32f,1.4f,12,BROWN);DrawSphere(position,.25f,GOLD);}
void Player::DrawArms() const{auto f=Forward();auto r=Vector3Normalize(Vector3CrossProduct(f,{0,1,0}));auto u=Vector3CrossProduct(r,f);auto p=Vector3Add(position,Vector3Scale(f,.65f-inventory.recoil*.13f));p=Vector3Add(p,Vector3Scale(u,-.24f-inventory.reloadAnimation*.3f));auto gun=Vector3Add(p,Vector3Scale(r,.28f));if(inventory.equipped==Weapon::Wrench){DrawCube(gun,.08f,.32f,.08f,GRAY);DrawCube(Vector3Add(gun,{0,.16f,0}),.19f,.09f,.1f,LIGHTGRAY);}else DrawCube(gun,.1f,.12f,inventory.equipped==Weapon::Shotgun?.55f:.32f,DARKGRAY);DrawSphere(Vector3Subtract(p,Vector3Scale(r,.28f)),.09f,SKYBLUE);}
void Enemy::Update(float dt,const World& world,Player& first,Player* second){
 if(!Alive())return;cooldown-=dt;if(stun>0){stun-=dt;return;}
 Player* target=&first;if(second&&second->health>0&&(first.health<=0||Vector3Distance(position,second->position)<Vector3Distance(position,first.position)))target=second;
 if(target->health<=0)return;Vector3 d=Vector3Subtract(target->position,position);d.y=0;float dist=Vector3Length(d);
 if(dist>1.3f)position=world.ResolveCollision(position,Vector3Add(position,Vector3Scale(Vector3Normalize(d),3.2f*dt)),.4f);
 else if(cooldown<=0){target->health=std::max(0.f,target->health-12);cooldown=1.2f;}
}
void Enemy::Draw() const{if(!Alive())return;DrawCylinder(position,.35f,.35f,1.6f,12,stun>0?SKYBLUE:MAROON);DrawSphere(Vector3Add(position,{0,1.65f,0}),.24f,BEIGE);}
void UpdateCompanion(Player& p,const Player& leader,const World& world,const std::vector<Enemy>& enemies,std::vector<Projectile>& shots,float dt){
 if(p.health<=0)return;p.cooldown-=dt;auto d=Vector3Subtract(leader.position,p.position);d.y=0;
 if(Vector3Length(d)>2.6f){p.yaw=std::atan2(d.x,d.z);p.position=world.ResolveCollision(p.position,Vector3Add(p.position,Vector3Scale(Vector3Normalize(d),4.6f*dt)),.4f);}
 const Enemy* nearest=nullptr;float best=14;
 for(const auto& e:enemies)if(e.Alive()){float dist=Vector3Distance(p.position,e.position);if(dist<best){best=dist;nearest=&e;}}
 if(nearest&&p.cooldown<=0){auto dir=Vector3Normalize(Vector3Subtract(Vector3Add(nearest->position,{0,1,0}),p.position));bool clear=true;for(float t=.5f;t<best;t+=.25f)if(world.CheckProjectileCollision(Vector3Add(p.position,Vector3Scale(dir,t)),.08f)){clear=false;break;}if(clear){p.cooldown=1.1f;p.yaw=std::atan2(dir.x,dir.z);shots.push_back({Vector3Add(p.position,Vector3Scale(dir,.55f)),Vector3Scale(dir,26),GOLD,20,1.5f,false,true});}}
 p.camera.position=p.position;p.camera.target=Vector3Add(p.position,p.Forward());
}
