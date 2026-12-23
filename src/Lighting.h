#pragma once
#include "raylib.h"
#include <vector>
#include "GameTypes.h"
class Lighting {
 Shader shader{};
 int eye=-1,light=-1, tint=-1;
public:
 void Init(){
 const char* vs=R"GLSL(#version 330
 in vec3 vertexPosition;
 in vec2 vertexTexCoord;
 in vec4 vertexColor;
 uniform mat4 mvp;
 uniform mat4 matModel;
 out vec3 pos;
 out vec2 uv;
 out vec4 color;
 void main(){pos=(matModel*vec4(vertexPosition,1)).xyz;uv=vertexTexCoord;color=vertexColor;gl_Position=mvp*vec4(vertexPosition,1);}
 )GLSL";
 const char* fs=R"GLSL(#version 330
 in vec3 pos;
 in vec2 uv;
 in vec4 color;
 uniform sampler2D texture0;
 uniform vec4 colDiffuse;
 uniform vec3 eyePos;
 uniform vec3 lightPos;
 uniform vec3 lightTint;
 out vec4 finalColor;
 void main(){
 vec4 base=texture(texture0,uv)*color*colDiffuse;
 float lamp=0.8/(1.0+0.12*dot(pos-vec3(0,5.6,0),pos-vec3(0,5.6,0)));
 float flash=1.5/(1.0+2.0*dot(pos-lightPos,pos-lightPos));
 vec3 lit=base.rgb*(vec3(.48,.65,.76)+lamp*vec3(1,.8,.55)+flash*lightTint);
 float fog=1.0-exp(-length(pos-eyePos)*.045);
 finalColor=vec4(mix(lit,vec3(.025,.12,.17),fog),base.a);
 }
 )GLSL";
 shader=LoadShaderFromMemory(vs,fs);eye=GetShaderLocation(shader,"eyePos");light=GetShaderLocation(shader,"lightPos");tint=GetShaderLocation(shader,"lightTint");
 }
 void Begin(Vector3 camera,const std::vector<Projectile>& shots){
 if(!IsShaderValid(shader))return;
 Vector3 p{0,-100,0},c{0,0,0};for(const auto& shot:shots)if(shot.isPlasmid||shot.color.r==ORANGE.r&&shot.color.g==ORANGE.g&&shot.color.b==ORANGE.b){p=shot.position;c={shot.color.r/255.f,shot.color.g/255.f,shot.color.b/255.f};break;}
 SetShaderValue(shader,eye,&camera,SHADER_UNIFORM_VEC3);SetShaderValue(shader,light,&p,SHADER_UNIFORM_VEC3);SetShaderValue(shader,tint,&c,SHADER_UNIFORM_VEC3);BeginShaderMode(shader);
 }
 void End(){if(IsShaderValid(shader))EndShaderMode();}
 void Close(){if(IsShaderValid(shader))UnloadShader(shader);shader={};}
};
