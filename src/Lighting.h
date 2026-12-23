#pragma once
#include "raylib.h"
#include <vector>
#include "GameTypes.h"
class Lighting {
 Shader shader{};
 int eye=-1,light=-1,tint=-1,count=-1,timeLoc=-1;
public:
 void Init(){
 const char* vs=R"GLSL(#version 330
 in vec3 vertexPosition;
 in vec2 vertexTexCoord;
 in vec4 vertexColor;
 in vec3 vertexNormal;
 out vec3 normal;
 uniform mat4 mvp;
 uniform mat4 matModel;
 out vec3 pos;
 out vec2 uv;
 out vec4 color;
 void main(){pos=(matModel*vec4(vertexPosition,1)).xyz;normal=mat3(transpose(inverse(matModel)))*vertexNormal;uv=vertexTexCoord;color=vertexColor;gl_Position=mvp*vec4(vertexPosition,1);}
 )GLSL";
 const char* fs=R"GLSL(#version 330
 in vec3 pos;
 in vec3 normal;
 in vec2 uv;
 in vec4 color;
 uniform sampler2D texture0;
 uniform vec4 colDiffuse;
 uniform vec3 eyePos;
 uniform vec3 lightPos[8];
 uniform vec3 lightTint[8];
 uniform int lightCount;
 uniform float oceanTime;
 out vec4 finalColor;
 void main(){
 vec4 base=texture(texture0,uv)*color*colDiffuse;
 float lamp=0.8/(1.0+0.12*dot(pos-vec3(0,5.6,0),pos-vec3(0,5.6,0)));
 vec3 n=length(normal)>.01?normalize(normal):vec3(0,1,0);
 vec3 illumination=vec3(.48,.65,.76)+lamp*vec3(1,.8,.55);
 for(int i=0;i<lightCount;i++){vec3 d=lightPos[i]-pos;float r2=dot(d,d);float diffuse=max(dot(n,d*inversesqrt(max(r2,.001))),0.0);illumination+=lightTint[i]*(.2+.8*diffuse)/(1.0+.45*r2);}
 vec3 viewDir=normalize(eyePos-pos);
 vec3 spec=vec3(0);
 for(int i=0;i<lightCount;i++){vec3 d=lightPos[i]-pos;vec3 h=normalize(normalize(d)+viewDir);spec+=lightTint[i]*pow(max(dot(n,h),0.0),24.0)/(1.0+dot(d,d));}
 float grain=fract(sin(dot(floor(pos*85.0),vec3(12.9898,78.233,37.719)))*43758.5453);
 float rust=smoothstep(.72,.9,sin(pos.x*3.1+sin(pos.z*4.2))*sin(pos.y*5.2+pos.z));
 float metal=step(base.b,base.r*.85)*step(.25,base.r);
 vec3 surface=mix(base.rgb*(.9+.2*grain),vec3(.31,.12,.045),rust*metal*.4);
 float caustic=pow(.5+.5*sin(pos.x*3.5+sin(pos.z*3.0+oceanTime)+oceanTime*.8),8.0);
 vec3 lit=surface*illumination+spec*.35+surface*vec3(.12,.25,.3)*caustic;
 float fog=1.0-exp(-length(pos-eyePos)*.045);
 finalColor=vec4(mix(lit,vec3(.025,.12,.17),fog),base.a);
 }
 )GLSL";
 shader=LoadShaderFromMemory(vs,fs);eye=GetShaderLocation(shader,"eyePos");light=GetShaderLocation(shader,"lightPos");tint=GetShaderLocation(shader,"lightTint[0]");light=GetShaderLocation(shader,"lightPos[0]");count=GetShaderLocation(shader,"lightCount");timeLoc=GetShaderLocation(shader,"oceanTime");
 }
 void Begin(Vector3 camera,const std::vector<Projectile>& shots){
 if(!IsShaderValid(shader))return;
 Vector3 p[8]={{0,5.6f,-6},{0,5.6f,6}},c[8]={{1,.65f,.3f},{1,.65f,.3f}};int n=2;
 for(const auto& shot:shots){if(n==8)break;if(shot.isPlasmid){p[n]=shot.position;c[n]={.3f,.9f,1.8f};++n;}}
 SetShaderValue(shader,eye,&camera,SHADER_UNIFORM_VEC3);SetShaderValueV(shader,light,p,SHADER_UNIFORM_VEC3,n);SetShaderValueV(shader,tint,c,SHADER_UNIFORM_VEC3,n);SetShaderValue(shader,count,&n,SHADER_UNIFORM_INT);float time=float(GetTime());SetShaderValue(shader,timeLoc,&time,SHADER_UNIFORM_FLOAT);BeginShaderMode(shader);
 }
 void End(){if(IsShaderValid(shader))EndShaderMode();}
 void Close(){if(IsShaderValid(shader))UnloadShader(shader);shader={};}
};
