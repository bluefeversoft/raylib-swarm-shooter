#pragma once
#include "raylib.h"

#include "PoolObject.hpp"
#include "Transform2D.hpp"
#include "Sprite.hpp"
#include "CircleCollider.hpp"

class Bullet : public PoolObject
{    
public:
    Bullet();

    void Update(float dt) override;
    void Draw() override;
    void Deactivate() override;
    
    void Activate(Vector2 pos, float angleDeg);

    Vector2 GetPosition() const { return _transform.position; }    
    const CircleCollider& GetCollider() const { return _collider; }
private:
    Transform2D _transform;
    Sprite _sprite;
    CircleCollider _collider;
    Vector2 _velocity = {0.0f, 0.0f};
    float _speed = 600.0f;
};