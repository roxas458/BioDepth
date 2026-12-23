#pragma once
#include "raylib.h"
enum class Surface { Steel, Brass, Wood, Concrete, Glass };
struct SurfaceMaterial {Color tint;float roughness;float metallic;};
inline constexpr SurfaceMaterial GetSurface(Surface s){
 switch(s){
 case Surface::Steel:return {{95,110,115,255},.35f,.85f};
 case Surface::Brass:return {{168,117,57,255},.4f,.8f};
 case Surface::Wood:return {{91,51,32,255},.8f,0};
 case Surface::Concrete:return {{62,69,72,255},.95f,0};
 case Surface::Glass:return {{40,140,170,110},.12f,0};
 }return {{255,255,255,255},1,0};
}
