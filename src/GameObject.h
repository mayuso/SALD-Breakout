
#pragma once
#include "sald.h"

// A Breakout object, drawn with Renderer2D directly (no Sald::Scene)
class GameObject
{
public:
    GameObject();
    GameObject(glm::vec2 pos, glm::vec2 size, const Sald::Texture* sprite, glm::vec3 color = glm::vec3(1.0f), glm::vec2 velocity = glm::vec2(0.0f, 0.0f));
    virtual ~GameObject();
    // object state
    glm::vec2 Position, Size, Velocity;
    glm::vec3 Color;
    float Rotation;
    bool IsSolid;
    bool Destroyed;
    // render state; the texture is owned by GameLayer
    const Sald::Texture* m_Texture;

    // draw sprite (inside a Renderer2D scene)
    virtual void Draw();
};