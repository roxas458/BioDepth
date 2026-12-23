#pragma once
#include "raylib.h"
#include <fstream>
#include <algorithm>
enum class GameScreen { MainMenu, Playing, Paused, Settings, GameOver };
struct GameSettings {
 int fps=60;
 float volume=.8f,sensitivity=.0025f;
 bool fullscreen=false;
 void Apply() const {
 SetTargetFPS(fps);
 SetMasterVolume(volume);
 if(IsWindowFullscreen()!=fullscreen) ToggleFullscreen();
 }
 void Save() const {std::ofstream f("settings.cfg");f<<fps<<' '<<volume<<' '<<sensitivity<<' '<<fullscreen;}
 void Load(){std::ifstream f("settings.cfg");GameSettings s;if(f>>s.fps>>s.volume>>s.sensitivity>>s.fullscreen){s.fps=std::clamp(s.fps,30,240);s.volume=std::clamp(s.volume,0.f,1.f);s.sensitivity=std::clamp(s.sensitivity,.0005f,.01f);*this=s;}}
};
inline bool MenuButton(const char* label,int y){
 Rectangle r{float(GetScreenWidth()/2-150),float(y),300,44};
 bool hover=CheckCollisionPointRec(GetMousePosition(),r);
 DrawRectangleRec(r,hover?Color{60,85,90,255}:Color{25,40,48,255});
 DrawRectangleLinesEx(r,1,GOLD);
 DrawText(label,int(r.x)+(300-MeasureText(label,20))/2,y+12,20,RAYWHITE);
 return hover&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
