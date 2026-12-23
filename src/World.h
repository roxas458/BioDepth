#pragma once
#include "GameTypes.h"
struct WallBlock { BoundingBox box; Color color; bool isGlass; };
struct DoorPortal { Vector3 position; LocationId targetLocation; Vector3 spawnPoint; std::string label; bool locked; };
class World {
public:
 LocationId currentLocation = LocationId::ATRIUM;
 std::vector<WallBlock> walls;
 std::vector<DoorPortal> portals;
 Vector3 bathyspherePos{0,1,-8};
 World();
 void LoadLocation(LocationId loc);
 void Draw() const;
 bool CheckCollision(Vector3 pos,float radius) const;
 bool CheckProjectileCollision(Vector3 pos,float radius) const;
 Vector3 ResolveCollision(Vector3 oldPos,Vector3 newPos,float radius) const;
};
