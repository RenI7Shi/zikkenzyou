#include "Inspector.h"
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

void GameObject::DrawInspector(Inspector& inspector)
{
    inspector.Header(m_Name);

    inspector.Header("Transform");
    inspector.Float("X", &m_Position.x, 1.0f, -10000.0f, 10000.0f);
    inspector.Float("Y", &m_Position.y, 1.0f, -10000.0f, 10000.0f);

    // 付いているコンポーネントを全部表示
    for (Component* component : m_Components)
    {
        inspector.Header(component->GetName());
        component->DrawInspector(inspector);
    }
}