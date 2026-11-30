#include "HPComponent.h"
#include "Inspector.h"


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
void HPComponent::DrawInspector(Inspector & inspector)
{
    inspector.Int("HP", &m_HP, 1, 0, 9999);
}