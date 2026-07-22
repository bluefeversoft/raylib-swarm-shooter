#pragma once
#include "raylib.h"


class Player;
class BulletManager;
class EnemyManager;


class DebugOverlay
{
public:
    void Init(const Player& player, const BulletManager& bulletManager, 
                const EnemyManager& enemyManager, const Camera2D& camera2D);
    void Draw() const;
private:
    const Player* _player = nullptr;
    const BulletManager* _bullets = nullptr;
    const EnemyManager* _enemies = nullptr;
    const Camera2D* _camera = nullptr;
};