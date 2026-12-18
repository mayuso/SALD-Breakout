
#pragma once
#include "sald.h"

// A Breakout object
class GameObject
{
public:
    GameObject();
    GameObject(glm::vec2 pos, glm::vec2 size, const Sald::AssetHandle<Sald::Texture> &texture, glm::vec3 color = glm::vec3(1.0f), glm::vec2 velocity = glm::vec2(0.0f, 0.0f));
    virtual ~GameObject();
    // object state
    glm::vec2 Position, Size, Velocity;
    glm::vec3 Color;
    float Rotation;
    bool IsSolid;
    bool Destroyed;
    // render state
    Sald::AssetHandle<Sald::Texture> m_Texture;

    // draw sprite (inside OnDraw)
    virtual void Draw();
};