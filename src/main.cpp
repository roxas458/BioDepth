#include "Entities.h"
#include "NetworkPlayers.h"
#include "Atmosphere.h"
#include "Lighting.h"
#include "SpatialAudio.h"
#include "Assets.h"
#include "Pickups.h"
#include "SaveSystem.h"
#include "GameInterface.h"
#include "raymath.h"
#include <algorithm>
#include <array>
int main(){
 InitWindow(1280,720,"BioDepth - Underwater FPS");InitAudioDevice();Lighting lighting;lighting.Init();SpatialAudio audio;audio.Init();Assets assets;const Model* supplyModel=assets.GetModel("assets/models/supply.glb");float stepTimer=0;GameSettings settings;settings.Load();settings.Apply();GameScreen screen=GameScreen::MainMenu;GameScreen previous=screen;SetExitKey(KEY_NULL);
 Net::Session net;Net::Input remote{};double lastInput=0;float sendTimer=0;uint32_t sequence=0;std::string ip="";float clientYaw=0,clientPitch=0;bool joining=false;
 World world;Player first,second;StoryState story;std::vector<Projectile> shots;
 std::array<std::vector<Enemy>,3> populations;
 std::array<std::vector<Pickup>,3> pickups;
 pickups[0]={{{2,1,-3},PickupType::Medkit},{{-2,1,6},PickupType::Ammo}};
 pickups[1]={{{-7,1,5},PickupType::Medkit},{{7,1,-5},PickupType::Eve}};
 pickups[2]={{{-5,1,5},PickupType::Ammo},{{5,1,-7},PickupType::Eve}};
 populations[1]={Enemy{{-4,0,4}},Enemy{{5,0,6}}};
 populations[2]={Enemy{{4,0,-5},80},Enemy{{6,0,5},80},Enemy{{0,0,7},100}};
 populations[1][1].type=EnemyType::Ranged;populations[2][0].type=EnemyType::Ranged;populations[2][2].type=EnemyType::Heavy;
 bool legacySplit=false;second.position={1.5f,1.7f,-7};
 const auto initialEnemies=populations;const auto initialItems=pickups;
 auto save=[&](const char* path){bool ok=SaveSystem::Save(path,world,first,second,story,populations,pickups,legacySplit);story.subtitle=ok?"Game saved.":"Save failed.";story.subtitleTimer=4;return ok;};
 auto load=[&](const char* path){bool ok=SaveSystem::Load(path,world,first,second,story,populations,pickups,legacySplit);if(ok){legacySplit=false;shots.clear();}else{story.subtitle="Invalid or missing save.";story.subtitleTimer=4;}return ok;};
 auto newGame=[&](){world=World{};first=Player{};second=Player{};second.position={1.5f,1.7f,-7};story=StoryState{};populations=initialEnemies;pickups=initialItems;legacySplit=false;shots.clear();save("checkpoint.sav");};
 while(!WindowShouldClose()){
 net.Poll([&](const uint8_t* data,size_t size){if(net.Hosting()){Net::Input i;if(Net::Decode(data,size,i)){remote=i;lastInput=GetTime();}}else if(Net::ApplySnapshot(data,size,world,first,second)){story.partnerAwakened=true;}});
 if(joining&&net.Connected()){joining=false;screen=GameScreen::Playing;DisableCursor();}
 if(net.Active()&&!net.Hosting()&&!net.Connected()&&screen==GameScreen::Playing){screen=GameScreen::MainMenu;EnableCursor();net.Close();}
 if(net.Hosting()&&net.Connected())story.partnerAwakened=true;
 if(IsKeyPressed(KEY_ESCAPE)){if(screen==GameScreen::Playing){screen=GameScreen::Paused;EnableCursor();}else if(screen==GameScreen::Paused){screen=GameScreen::Playing;DisableCursor();}}
 if(screen!=GameScreen::Playing){
 BeginDrawing();ClearBackground({8,22,32,255});DrawText("BIODEPTH",GetScreenWidth()/2-110,65,40,GOLD);
 if(screen==GameScreen::Settings){
 if(MenuButton(TextFormat("FPS limit: %d",settings.fps),150))settings.fps=settings.fps==60?120:60;
 if(MenuButton(TextFormat("Volume: %.0f%%",settings.volume*100),205))settings.volume=settings.volume>=.99f?0:std::min(1.f,settings.volume+.2f);
 if(MenuButton(TextFormat("Mouse sensitivity: %.4f",settings.sensitivity),260))settings.sensitivity=settings.sensitivity>=.005f?.001f:settings.sensitivity+.001f;
 if(MenuButton(settings.fullscreen?"Fullscreen: On":"Fullscreen: Off",315))settings.fullscreen=!settings.fullscreen;
 if(MenuButton("Apply and return",370)){settings.Apply();settings.Save();screen=previous;}
 }else{
 if(MenuButton(screen==GameScreen::Paused?"Resume":"New Game",180)){if(screen!=GameScreen::Paused)newGame();screen=GameScreen::Playing;DisableCursor();}
 if(MenuButton(screen==GameScreen::Paused?"Save Game":"Continue",235)){if(screen==GameScreen::Paused)save("manual.sav");else if(load("checkpoint.sav")){screen=GameScreen::Playing;DisableCursor();}}
 if(MenuButton("Load Game",290)&&load("manual.sav")){screen=GameScreen::Playing;DisableCursor();}
 if(MenuButton("Settings",345)){previous=screen;screen=GameScreen::Settings;}
 if(screen==GameScreen::MainMenu){if(MenuButton("Host Game",455)){if(net.Host()){newGame();story.partnerAwakened=true;screen=GameScreen::Playing;DisableCursor();}} if(MenuButton("Join Game",510)){joining=net.Join(ip);} DrawText(("IPv4: "+ip).c_str(),GetScreenWidth()/2-150,565,20,GOLD);for(int k=GetCharPressed();k>0;k=GetCharPressed())if(ip.size()<15&&((k>=48&&k<=57)||k==46))ip+=char(k);if(IsKeyPressed(KEY_BACKSPACE)&&!ip.empty())ip.pop_back();if(joining)DrawText("Connecting...",20,40,20,GOLD);}
 if(MenuButton("Quit",400)){EndDrawing();break;}
 if(story.subtitleTimer>0){DrawText(story.subtitle.c_str(),20,GetScreenHeight()-40,20,GOLD);story.subtitleTimer-=GetFrameTime();}
 }
 EndDrawing();continue;
 }
 float dt=std::min(GetFrameTime(),.05f);bool client=net.Active()&&!net.Hosting();
 if(client){auto m=GetMouseDelta();clientYaw=std::remainder(clientYaw-m.x*settings.sensitivity,2*PI);clientPitch=Clamp(clientPitch-m.y*settings.sensitivity,-1.45f,1.45f);Net::Input i{++sequence,uint16_t((IsKeyDown(KEY_W)?1:0)|(IsKeyDown(KEY_S)?2:0)|(IsKeyDown(KEY_A)?4:0)|(IsKeyDown(KEY_D)?8:0)|(IsKeyDown(KEY_SPACE)?16:0)|(IsMouseButtonDown(MOUSE_BUTTON_LEFT)?32:0)|(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)?64:0)|(IsKeyDown(KEY_R)?128:0)|(IsKeyDown(KEY_ONE)?256:0)|(IsKeyDown(KEY_TWO)?512:0)|(IsKeyDown(KEY_THREE)?1024:0)|(IsKeyDown(KEY_F)?2048:0)),int16_t(clientYaw*4096),int16_t(clientPitch*4096)};net.Send(Net::Encode(i));}
 if(!client){if(IsKeyPressed(KEY_F5)&&first.health>0)save("manual.sav");if(IsKeyPressed(KEY_F9))load("manual.sav");story.subtitleTimer-=dt;
 if(first.health>0&&IsKeyPressed(KEY_E)){
 if(!story.partnerAwakened&&world.currentLocation==LocationId::ATRIUM&&Vector3Distance(first.position,world.bathyspherePos)<3.5f){
 story.partnerAwakened=true;story.objective="Clear the Medical Bay.";story.subtitle="Companion online.";story.subtitleTimer=7;save("checkpoint.sav");
 }else{
 for(size_t i=0;i<world.portals.size();++i){
 const auto portal=world.portals[i];
 if(Vector3Distance(first.position,portal.position)>=2.5f)continue;
 if(portal.locked&&!story.labUnlocked){story.subtitle="Access denied. Clear the Medical Bay first.";story.subtitleTimer=4;break;}
 world.LoadLocation(portal.targetLocation);first.position=portal.spawnPoint;second.position=Vector3Add(portal.spawnPoint,{1.2f,0,0});first.velocityY=second.velocityY=0;shots.clear();save("checkpoint.sav");break;
 }
 }
 }
 auto& enemies=populations[static_cast<size_t>(world.currentLocation)];
 auto& items=pickups[static_cast<size_t>(world.currentLocation)];
 first.mouseSensitivity=settings.sensitivity;
 auto oldPosition=first.position;size_t oldShots=shots.size();float oldReload=first.inventory.reloadAnimation;
 first.Update(dt,world,shots);audio.Update();stepTimer-=dt;if(stepTimer<=0&&first.grounded&&Vector3Distance(oldPosition,first.position)>.015f){audio.Step(first.position,first.camera);stepTimer=.38f;}if(first.inventory.reloadAnimation>oldReload)audio.Reload(first.position,first.camera);
 if(net.Hosting()&&net.Connected()){if(GetTime()-lastInput>.3)remote.buttons=0;Net::MoveRemote(second,remote,world,dt,shots);}else if(story.partnerAwakened)UpdateCompanion(second,first,world,enemies,shots,dt);
 for(Player* p:{&first,story.partnerAwakened?&second:nullptr})if(p&&p->health>0){bool interact=p==&first?IsKeyPressed(KEY_F):(net.Hosting()&&net.Connected()&&(remote.buttons&2048));if(interact){for(auto& e:enemies)if(!e.Alive()&&!e.looted&&Vector3Distance(p->position,e.position)<2.5f){e.looted=true;p->reserve+=6;p->inventory.shellReserve+=2;break;}Player* other=p==&first?&second:&first;if(story.partnerAwakened&&other->health<=0&&Vector3Distance(p->position,other->position)<2.5f)other->health=40;}}
 if(first.health<=0&&(!story.partnerAwakened||second.health<=0)&&IsKeyPressed(KEY_ENTER)){if(!load("checkpoint.sav"))newGame();}
 for(auto& item:items){item.Collect(first);if(story.partnerAwakened)item.Collect(second);}
 for(auto& e:enemies)e.Update(dt,world,first,story.partnerAwakened?&second:nullptr,shots);
 if(shots.size()>oldShots)audio.Fire(shots[oldShots].position,first.camera,shots[oldShots].isPlasmid);
 for(auto it=shots.begin();it!=shots.end();){
 auto& p=*it;p.lifeTime-=dt;bool hit=false;
 int steps=std::max(1,int(Vector3Length(p.velocity)*dt/.1f)+1);
 for(int j=0;j<steps&&!hit;++j){
 p.position=Vector3Add(p.position,Vector3Scale(p.velocity,dt/steps));
 hit=world.CheckProjectileCollision(p.position,.08f);
 if(!hit&&!p.fromPlayer){for(Player* target:{&first,story.partnerAwakened?&second:nullptr})if(target&&target->health>0&&CheckCollisionBoxSphere({Vector3Add(target->position,{-.4f,-1.7f,-.4f}),Vector3Add(target->position,{.4f,.2f,.4f})},p.position,.08f)){target->health=std::max(0.f,target->health-p.damage);hit=true;break;}}
 if(!hit&&p.fromPlayer)for(auto& e:enemies)if(e.Alive()&&CheckCollisionBoxSphere({Vector3Add(e.position,{-.4f,0,-.4f}),Vector3Add(e.position,{.4f,1.9f,.4f})},p.position,.08f)){
 e.health-=p.damage;if(p.isPlasmid)e.stun=3;if(!e.Alive())++story.enemiesDefeated;hit=true;break;}
 }
 if(hit||p.lifeTime<=0)it=shots.erase(it);else ++it;
 }
 bool cleared=std::none_of(enemies.begin(),enemies.end(),[](const Enemy& e){return e.Alive();});
 if(world.currentLocation==LocationId::MEDICAL_BAY&&cleared&&!story.labUnlocked){story.labUnlocked=true;story.objective="Return to the Atrium and enter the Plasmid Lab.";story.subtitle="Lab access granted.";story.subtitleTimer=7;save("checkpoint.sav");}
 if(world.currentLocation==LocationId::ATRIUM&&story.labUnlocked)for(auto& p:world.portals)if(p.targetLocation==LocationId::PLASMID_LAB)p.locked=false;
 if(world.currentLocation==LocationId::PLASMID_LAB&&cleared&&story.chapter==1){story.chapter=2;story.objective="Demo chapter complete.";story.subtitle="Reactor stabilized.";story.subtitleTimer=10;save("checkpoint.sav");}
 if(net.Hosting()&&net.Connected()){sendTimer+=dt;if(sendTimer>=.05f){sendTimer=0;net.Send(Net::Snapshot(world,first,second));}}
 }
 auto& enemies=populations[static_cast<size_t>(world.currentLocation)];auto& items=pickups[static_cast<size_t>(world.currentLocation)];
 auto scene=[&](bool p2){lighting.Begin(p2?second.camera.position:first.camera.position,shots);world.Draw();DrawAtmosphere(world,float(GetTime()));for(const auto& item:items){if(supplyModel&&!item.collected)DrawModel(*supplyModel,item.position,.35f,WHITE);else item.Draw();}if(p2){first.DrawModel();second.DrawArms();}else{first.DrawArms();if(story.partnerAwakened)second.DrawModel();}for(const auto& e:enemies)e.Draw();for(const auto& p:shots)DrawSphere(p.position,p.isPlasmid?.16f:.07f,p.color);lighting.End();};
 auto hud=[&](const Player& p,int x,int width){DrawCircle(x+width/2,GetScreenHeight()/2,3,GOLD);DrawRectangle(x+12,12,240,92,Fade(BLACK,.7f));DrawText(TextFormat("Health: %.0f",p.health),x+22,22,20,RED);DrawText(TextFormat("EVE: %.0f",p.eve),x+22,48,20,SKYBLUE);DrawText(p.inventory.equipped==Weapon::Wrench?"Wrench":p.inventory.equipped==Weapon::Shotgun?TextFormat("Shotgun: %d / %d",p.inventory.shells,p.inventory.shellReserve):TextFormat("Revolver: %d / %d",p.ammo,p.reserve),x+22,74,20,GOLD);DrawText(TextFormat("Medkits: %d  EVE kits: %d",p.inventory.medkits,p.inventory.eveInjectors),x+22,102,16,RAYWHITE);if(p.health<=0)DrawText("DOWN",x+width/2-40,400,24,RED);};
 BeginDrawing();ClearBackground({8,22,32,255});
 BeginMode3D(client?second.camera:first.camera);scene(client);EndMode3D();hud(client?second:first,0,GetScreenWidth());if(net.Active())DrawText(net.Connected()?TextFormat("LAN: %u ms",net.Ping()):"LAN waiting",GetScreenWidth()-200,20,20,GOLD);
 DrawText(story.objective.c_str(),20,120,18,RAYWHITE);if(first.health<=0&&(!story.partnerAwakened||second.health<=0))DrawText("ENTER - Restore checkpoint",20,210,22,RED);DrawText("F - Loot / revive",20,235,16,GOLD);
 if(!story.partnerAwakened&&world.currentLocation==LocationId::ATRIUM&&Vector3Distance(first.position,world.bathyspherePos)<3.5f)DrawText("E - Activate companion",20,150,20,GOLD);
 for(const auto& p:world.portals)if(Vector3Distance(first.position,p.position)<2.5f)DrawText(p.label.c_str(),20,180,20,p.locked?RED:GREEN);
 if(story.subtitleTimer>0)DrawText(story.subtitle.c_str(),20,680,20,GOLD);
 EndDrawing();
 }
 assets.Clear();lighting.Close();audio.Close();CloseAudioDevice();CloseWindow();return 0;
}
