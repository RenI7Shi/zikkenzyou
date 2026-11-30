#pragma once
#include "Component.h"

//

class HPComponent : public Component
{
private:
    int m_HP;
public:
    // ‰½‚àŽw’è‚µ‚È‚¯‚ê‚Î100
    HPComponent(int hp = 100);

    void Damage(int damage);
    const char* GetName() const override { return "HPComponent"; }
    void DrawInspector(Inspector& inspector) override;
    int GetHP();
};