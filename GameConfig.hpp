#pragma once
#include "raylib.h"

#include <array>

namespace GameConfig {
    inline bool SHOW_DEBUG = true;
    constexpr float OFFSCREEN_POS = -9999.0f;
    constexpr Vector2 OFFSCREEN_POSITION = { OFFSCREEN_POS, OFFSCREEN_POS };
    
    constexpr float BOUNDS_MARGIN = 100.0f;
    constexpr float SPAWN_EDGE_MARGIN = 100.0f;
    constexpr int BASE_W = 1280;
    constexpr int BASE_H = 720;

    constexpr float HALF_BASE_W = BASE_W * 0.5f;
    constexpr float HALF_BASE_H = BASE_H * 0.5f;

    inline float MAP_W = 0.0f;
    inline float MAP_H = 0.0f;

    inline Vector2 MapCenter()
    {
        return { MAP_W * 0.5f, MAP_H * 0.5f };
    }

    inline bool IsOutsideMap(Vector2 pos)
    {
        return pos.x < -BOUNDS_MARGIN || pos.x > MAP_W + BOUNDS_MARGIN || 
                pos.y < -BOUNDS_MARGIN || pos.y > MAP_H + BOUNDS_MARGIN;
    }

    // Player
    constexpr float PLAYER_INV_TIME = 1.5f;
    constexpr int PLAYER_MAX_HEALTH = 1;
    constexpr float PLAYER_COLLIDER_RADIUS = 22.0f;
    constexpr float PLAYER_SCALE = 0.3f;
    constexpr float PLAYER_SPEED = 200.0f;
    constexpr float AIM_SENSITIVITY = 0.15f;
    constexpr Vector2 PLAYER_PIVOT = { 0.31f, 0.58f };
    constexpr Vector2 PLAYER_MUZZLE_OFFSET = { 54.0f, 8.0f };

    // Health Potion
    constexpr int HEALTH_DROP_CHANCE = 50;
    constexpr float HEALTH_POTION_LIFETIME = 5.0f;


    // Collision
    constexpr unsigned char WALKABLE_THRESHOLD = 240;

    // Waves
    constexpr int WAVE_ENEMY_BASE = 8;
    constexpr int WAVE_ENEMY_RAMP = 4;    
    constexpr float WAVE_TIME_LIMIT = 45.0f;
    constexpr float WAVE_PAUSE = 2.0f;
    constexpr int WAVE_BONUS_BASE = 50;

    // Minimap
    constexpr int MINIMAP_SIZE = 150;
    constexpr int MINIMAP_PAD = 10;

    // Books
    constexpr std::array<int, 3> WAVE_BOOK_COUNTS = { 3, 4, 5 };

}
