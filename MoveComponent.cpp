#include "MoveComponent.h"
#include "GameObject.h"   // ★追加：GetOwner()の中身を使うため
#include "Inspector.h"
#include <cstdio>
#include <Windows.h>
#include <algorithm>

MoveComponent::MoveComponent(float speed, float acceleration)
    : m_MaxSpeed(speed), m_Acceleration(acceleration)
{
    m_Velocity.x = 0.0f;
    m_Velocity.y = 0.0f;
}

void MoveComponent::Update()
{
    // ★ m_Position の代わりに所有者を確認
    GameObject* owner = GetOwner();
    if (owner == nullptr)
    {
        return;
    }

    // ……入力方向と速度の計算はそのまま……

    // ★ 座標を更新（ここを書き換え）
    Vector2 pos = owner->GetPosition();
    pos.x += m_Velocity.x;
    pos.y += m_Velocity.y;
    owner->SetPosition(pos.x, pos.y);
}

void MoveComponent::DrawInspector(Inspector& inspector)
{
    inspector.Float("Max Speed", &m_MaxSpeed, 0.1f, 0.0f, 50.0f);
    inspector.Float("Acceleration", &m_Acceleration, 0.01f, 0.0f, 5.0f);

    char buf[64];
    snprintf(buf, sizeof(buf), "%.2f, %.2f", m_Velocity.x, m_Velocity.y);
    inspector.Text("Velocity", buf);   // 表示だけ
}
// SetSpeed / SetAcceleration / GetSpeed / GetAcceleration はそのまま