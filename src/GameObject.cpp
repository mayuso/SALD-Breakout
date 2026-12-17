#include "GameObject.h"


GameObject::GameObject()
    : Position(0.0f, 0.0f), Size(1.0f, 1.0f), Velocity(0.0f), Color(1.0f), Rotation(0.0f), IsSolid(false), Destroyed(false), m_Texture(nullptr) { }

GameObject::GameObject(glm::vec2 pos, glm::vec2 size, const Sald::Texture* texture, glm::vec3 color, glm::vec2 velocity)
    : Position(pos), Size(size), Velocity(velocity), Color(color), Rotation(0.0f), IsSolid(false), Destroyed(false), m_Texture(texture) { }


GameObject::~GameObject()
{
}

void GameObject::Draw()
{
    Sald::Renderer2D::DrawQuad(this->Position, this->Size, this->Rotation, this->m_Texture, glm::vec4(this->Color, 1.0f));
}