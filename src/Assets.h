#pragma once
#include "raylib.h"
#include <string>
#include <unordered_map>
class Assets {
 std::unordered_map<std::string,Model> models;
 std::unordered_map<std::string,Texture2D> textures;
public:
 Assets()=default;
 Assets(const Assets&)=delete;
 Assets& operator=(const Assets&)=delete;
 ~Assets(){Clear();}
 void Clear(){for(auto& e:models)UnloadModel(e.second);models.clear();for(auto& e:textures)UnloadTexture(e.second);textures.clear();}
 const Model* GetModel(const std::string& path){
 auto it=models.find(path);if(it!=models.end())return &it->second;
 if(!FileExists(path.c_str()))return nullptr;
 Model m=LoadModel(path.c_str());if(!IsModelValid(m)){UnloadModel(m);return nullptr;}
 return &models.emplace(path,m).first->second;
 }
 const Texture2D* GetTexture(const std::string& path){
 auto it=textures.find(path);if(it!=textures.end())return &it->second;
 if(!FileExists(path.c_str()))return nullptr;
 Texture2D t=LoadTexture(path.c_str());if(!IsTextureValid(t))return nullptr;
 return &textures.emplace(path,t).first->second;
 }
};
