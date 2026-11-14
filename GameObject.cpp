#include "GameObject.h"

GameObject::GameObject()
{
    m_Position.x = 0.0f;
    m_Position.y = 0.0f;
}

GameObject::~GameObject()
{
    for (Component* component : m_Components)
    {
        delete component;
    }

    m_Components.clear();
}

void GameObject::SetPosition(float x, float y)
{
    m_Position.x = x;
    m_Position.y = y;
}

float GameObject::GetX() const
{
    return m_Position.x;
}

float GameObject::GetY() const
{
    return m_Position.y;
}