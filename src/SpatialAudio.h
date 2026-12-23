#pragma once
#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <cmath>
#include <cstdint>
#include <algorithm>
class SpatialAudio {
 Sound fire{},step{},reload{},ocean{},plasmid{};
 bool ready=false;
 static Sound Tone(float seconds,int kind){
 constexpr int rate=22050;std::vector<int16_t> pcm(size_t(seconds*rate));uint32_t seed=1234567;
 for(size_t i=0;i<pcm.size();++i){float t=float(i)/rate;seed=1664525u*seed+1013904223u;float noise=float(seed>>16)/32768.f-1.f;
 float env=std::exp(-t*(kind==0?16.f:kind==1?25.f:kind==2?10.f:kind==4?7.f:0.f));
 float v=kind==3?(.12f*std::sin(t*6.283185f*42)+.035f*noise):kind==4?(.4f*std::sin(t*6.283185f*(260+400*t))+.15f*noise)*env:(.6f*noise+.25f*std::sin(t*6.283185f*(kind==0?90:kind==1?55:400)))*env;
 pcm[i]=int16_t(std::clamp(v,-1.f,1.f)*18000);}
 Wave w{};w.frameCount=static_cast<unsigned>(pcm.size());w.sampleRate=rate;w.sampleSize=16;w.channels=1;w.data=pcm.data();return LoadSoundFromWave(w);
 }
 void PlayAt(Sound s,Vector3 source,const Camera3D& listener,float gain){
 if(!ready||!IsSoundValid(s))return;auto delta=Vector3Subtract(source,listener.position);float dist=Vector3Length(delta);auto right=Vector3Normalize(Vector3CrossProduct(Vector3Subtract(listener.target,listener.position),listener.up));float pan=dist>.01f?Vector3DotProduct(Vector3Scale(delta,1/dist),right):0;
 SetSoundVolume(s,gain/(1+.18f*dist*dist));SetSoundPan(s,std::clamp(.5f-.5f*pan,0.f,1.f));PlaySound(s);
 }
public:
 void Init(){if(!IsAudioDeviceReady())return;fire=Tone(.25f,0);step=Tone(.13f,1);reload=Tone(.3f,2);ocean=Tone(4,3);plasmid=Tone(.5f,4);ready=true;}
 void Fire(Vector3 p,const Camera3D& c,bool electric){PlayAt(electric?plasmid:fire,p,c,.85f);}
 void Step(Vector3 p,const Camera3D& c){PlayAt(step,p,c,.35f);}
 void Reload(Vector3 p,const Camera3D& c){PlayAt(reload,p,c,.5f);}
 void Update(){if(ready&&IsSoundValid(ocean)&&!IsSoundPlaying(ocean)){SetSoundVolume(ocean,.18f);PlaySound(ocean);}}
 void Close(){if(!ready)return;for(Sound s:{fire,step,reload,ocean,plasmid})if(IsSoundValid(s))UnloadSound(s);ready=false;}
};
