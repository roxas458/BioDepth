#pragma once
#include "raylib.h"
#include <string>
#include <vector>

enum class LocationId { ATRIUM, MEDICAL_BAY, PLASMID_LAB };
enum class PlasmidType { ELECTRO_BOLT, INCINERATE };

struct Projectile {
    Vector3 position;
    Vector3 velocity;
    Color color;
    float damage;
    float lifeTime;
    bool isPlasmid;
    bool fromPlayer;
};

struct StoryState {
    int chapter = 1;
    std::string objective = "Find your partner in the atrium.";
    std::string subtitle = "Welcome to the underwater city.";
    float subtitleTimer = 8.0f;
    bool partnerAwakened = false;
    bool labUnlocked = false;
    int enemiesDefeated = 0;
};
