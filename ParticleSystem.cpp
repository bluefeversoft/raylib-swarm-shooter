#include "ParticleSystem.hpp"

#include "raylib.h"
#include "raymath.h"

#include "ResourceManager.hpp"
#include "SwarmUtils.hpp"

  
void ParticleSystem::Init(const ParticleConfig& config)
{
    _config = config;
    _texture = &RM::get().GetTexture(config.textureKey);
    _pool.resize(POOL_SIZE);
}

void ParticleSystem::Update(float dt)
{
    for (auto& p : _pool)
    {
        if(!p.active) continue;
        p.position.x += p.velocity.x * dt;
        p.position.y += p.velocity.y * dt;

        float dragFactor = 1.0f - _config.drag * dt;
        if(dragFactor < 0.0f) dragFactor = 0.0f;

        p.velocity.x *= dragFactor;
        p.velocity.y *= dragFactor;

        p.lifetime += dt;
        if(p.lifetime > p.maxLifetime) p.active = false;
    }
}

void ParticleSystem::Draw() const
{
    for (auto& p : _pool)
    {
        if(!p.active) continue;

        float w = (float)_texture->width * p.scale;
        float h = (float)_texture->height * p.scale;
        Rectangle src = {0, 0, (float)_texture->width, (float)_texture->height};
        Rectangle dest = {p.position.x, p.position.y, w, h};
        Vector2 origin = { w * 0.5f, h * 0.5f };

        Color colour = _config.tint;
        if(_config.fadeOut)
        {
            float t = p.lifetime / p.maxLifetime;
            float alpha = (t < 0.7f) ? 1.0f : (1.0f - t) / 0.3f;
            colour = ColorAlpha(colour, alpha);
        }

        DrawTexturePro(*_texture, src, dest, origin, 0.0f, colour);
    }
}

void ParticleSystem::Emit(Vector2 origin)
{
    int spawned = 0;
    for (auto& p : _pool)
    {
        if(spawned >= _config.count) break;
        if(p.active) continue;

        p.position = origin;
        p.lifetime = 0.0f;
        p.maxLifetime = RandomFloat(_config.lifetimeMin, _config.lifetimeMax);
        p.scale = RandomFloat(_config.scaleMin, _config.scaleMax);
        float angle = RandomFloat(0.0f, 360.0f);
        float speed = RandomFloat(_config.speedMin, _config.speedMax);
        p.velocity = Direction(angle) * speed;
        p.active = true;
        spawned++;
    }
}

bool ParticleSystem::IsIdle() const
{
    for (auto& p : _pool)
        if(p.active)
            return false;
    return true;
}