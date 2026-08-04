#pragma once
#include "raylib.h"

#include "Enemy.hpp"
#include "PoolManager.hpp"

#include <vector>


class Player;


class EnemyManager : public PoolManager<Enemy>
{
public:
    void Init(Player *player);
    void SpawnBatch(int count);
    void Update(float dt) override;

    bool IsBatchComplete() const { return _batchRemaining == 0 && CountAlive() == 0; }

private:
    void Spawn(const EnemyDef& def, Vector2 pos);
    Vector2 pickSpawnPoint() const;

    std::vector<EnemyDef> _defs;
    
    Player* _player = nullptr;
    float _staggerInterval = 0.15f;
    float _staggerTimer = 0.0f;
    int _batchRemaining = 0;
};
