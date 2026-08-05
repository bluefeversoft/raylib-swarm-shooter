#pragma once
#include "raylib.h"
#include "raymath.h"

#include "GameConfig.hpp"

#include <cmath>

inline Vector2 Direction(float angleDeg)
{
    float rad = angleDeg * DEG2RAD;
    return { cosf(rad), sinf(rad) };
}

inline float RandomFloat(float min, float max)
{
    return min + (max - min) * (float)GetRandomValue(0, RAND_MAX) / (float)RAND_MAX;
}

inline float AngleToTargetDeg(Vector2 from, Vector2 to)
{
    Vector2 delta = to - from;
    return atan2f(delta.y, delta.x) * RAD2DEG;
}



inline Vector2 RandomSpawnPoint(Vector2 avoidPosition, float minDistance)
{
    float minDistSq = minDistance * minDistance;

    Vector2 canditate;

    do {
        canditate.x = RandomFloat(GameConfig::SPAWN_EDGE_MARGIN, GameConfig::MAP_W - GameConfig::SPAWN_EDGE_MARGIN);
        canditate.y = RandomFloat(GameConfig::SPAWN_EDGE_MARGIN, GameConfig::MAP_H - GameConfig::SPAWN_EDGE_MARGIN);
    } while(Vector2DistanceSqr(canditate, avoidPosition) < minDistSq);


    return canditate;
}


inline void DrawCenteredText(const char* text, int yPos, int fontSize, Color tint)
{
    int xPos = (GameConfig::BASE_W - MeasureText(text, fontSize)) / 2;
    DrawText(text, xPos, yPos, fontSize, tint);
}