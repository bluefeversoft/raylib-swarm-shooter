#pragma once
#include "raylib.h"

#include "HealthPotion.hpp"
#include "PoolManager.hpp"


class HealthPotionManager : public PoolManager<HealthPotion>
{
public:
    void Spawn(Vector2 pos);
};
