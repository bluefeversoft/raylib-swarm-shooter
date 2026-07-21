#pragma once
#include "raylib.h"

#include "HealthPotion.hpp"
#include "PoolManager.hpp"

#include <vector>
#include <memory>

class HealthPotionManager : public PoolManager<HealthPotion>
{
public:
    void Spawn(Vector2 pos);
};
