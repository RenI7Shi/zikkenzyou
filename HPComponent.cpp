#include "HPComponent.h"


HPComponent::HPComponent(int hp)
{
    m_HP = hp;
}

void HPComponent::Damage(int damage)
{
    m_HP -= damage;
}

int HPComponent::GetHP()
{
    return m_HP;
}