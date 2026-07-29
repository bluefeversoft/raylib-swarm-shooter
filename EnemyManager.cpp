#include "EnemyManager.hpp"

#include "raylib.h"
#include "raymath.h"

#include "GameConfig.hpp"
#include "SwarmUtils.hpp"
#include "Player.hpp"


void EnemyManager::Init(Player *player)
{
    _player = player;
}

Vector2 EnemyManager::pickSpawnPoint() const
{
    return RandomSpawnPoint(_player->GetPosition(), 200.f);
}

void EnemyManager::SpawnBatch(int count)
{
    _batchRemaining = count;
    _staggerTimer = 0.0f;
    TraceLog(LOG_INFO, "ENEMY_MGR: Batch of %d enemies queued", count);
}

void EnemyManager::Spawn(Vector2 pos)
{
    auto* enemy = spawnInPool();
    
    enemy->Activate(pos);
    enemy->SetPlayer(_player);

    TraceLog(LOG_INFO, "ENEMY_MGR: Pool growing (size: %d)", (int)_pool.size());
}

void EnemyManager::Update(float dt)
{
    if(_batchRemaining > 0)
    {
        //Spawn(pickSpawnPoint());
        //_batchRemaining--;
        _staggerTimer -= dt;
        if(_staggerTimer < 0.0f)
        {
            _staggerTimer = _staggerInterval;
            _batchRemaining--;
            Spawn(pickSpawnPoint());
        }
    }
    PoolManager<Enemy>::Update(dt);
}
