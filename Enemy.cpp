#include "Enemy.hpp"

#include "raylib.h"

#include "ResourceKeys.hpp"
#include "Player.hpp"
#include "GameConfig.hpp"
#include "SwarmUtils.hpp"


void Enemy::Init(const EnemyDef& def)
{
    _spriteMove.Init(
        def.move.textureKey, def.move.frameWidth, def.move.frameHeight,
        def.move.frameCount, def.move.framesPerSecond, def.move.loop
    );
    _spriteMove.rotationOffset = def.move.rotationOffset;
    _spriteDeath.Init(
        def.death.textureKey, def.death.frameWidth, def.death.frameHeight,
        def.death.frameCount, def.death.framesPerSecond, def.death.loop
    );
    _spriteDeath.rotationOffset = def.death.rotationOffset;
    _transform.scale = def.scale;
    _transform.rotation = 0.0f;
    _speed = def.speed;
    _collider.Init(def.colliderRadius, _transform);
    _retargetMin = def.retargetMin;
    _retargetMax = def.retargetMax;
    _behaviour = def.behaviour;
    _turnSpeed = def.turnSpeed;
    _spawnPuff.Init(def.spawnPuff);
    _deathPuff.Init(def.deathPuff);
}


void Enemy::Kill()
{
    if(_state == EnemyState::Dying) return;

    _state = EnemyState::Dying;
    _spriteDeath.Reset();
    _deathPuff.Emit(_transform.position);
}

void Enemy::Retarget()
{
    _transform.LookAt(_player->GetPosition());
    _retargetTimer = RandomFloat(_retargetMin, _retargetMax);
}

void Enemy::homingSteer(float dt)
{
    float desired = AngleToTargetDeg(_transform.position, _player->GetPosition());
    float diff = desired - _transform.rotation;

    while (diff > 180.0f) diff -= 360.0f;
    while (diff < -180.0f) diff += 360.0f;

    float maxStep = _turnSpeed * dt;
    if(diff > maxStep) diff = maxStep;
    if(diff < -maxStep) diff = -maxStep;
    _transform.rotation += diff;
}

void Enemy::Update(float dt)
{
    _spawnPuff.Update(dt);
    _deathPuff.Update(dt);
    if(!_alive) return;

    switch (_state)
    {
    case EnemyState::Moving:
        if(_behaviour == EnemyBehaviour::Homing)
        {
            homingSteer(dt);
        }
        else
        {
            _retargetTimer -= dt;
            if(_retargetTimer < 0.0f) Retarget();
        }
        
        _transform.MoveForward(_speed * dt);
        _spriteMove.Update(dt);
        break;
    case EnemyState::Dying:
        _spriteDeath.Update(dt);
        if(_spriteDeath.finished && _deathPuff.IsIdle()) Deactivate();
    
    default:
        break;
    }
}

void Enemy::Activate(Vector2 position)
{
    _alive = true;
    _transform.position = position;
    _transform.LookAt(_player->GetPosition());
    _retargetTimer = 0.0f;
    _state = EnemyState::Moving;
    _spriteDeath.Reset();
    _spriteMove.Reset();
    _spawnPuff.Emit(position);
}

void Enemy::Deactivate()
{
    _alive = false;
    _transform.position = GameConfig::OFFSCREEN_POSITION;
}

void Enemy::Draw()
{
    if(!_alive) return;

    switch (_state)
    {
    case EnemyState::Moving:
        _spriteMove.Draw(_transform);
        break;
    case EnemyState::Dying:
        _spriteDeath.Draw(_transform);
    }
    _collider.DrawDebug();
    _spawnPuff.Draw();
    _deathPuff.Draw();
}

void Enemy::SetPosition(Vector2 position)
{
    _transform.position = position;
}

void Enemy::SetPlayer(const Player* player)
{
    _player = player;
}
