#pragma once

#include "Component.h"
#include "Vector.h"

class Inspector;

class MoveComponent : public Component
{
private:

    // 現在の移動速度
    Vector2 m_Velocity;

    // 最大速度
    float m_MaxSpeed;

    // 加速度
    float m_Acceleration;

    // ★ Vector2* m_Position は削除（所有者から取得する）

public:
    const char* GetName() const override { return "MoveComponent"; }
    void DrawInspector(Inspector& inspector) override;
    // MoveComponent
    // 所有者(GameObject)の座標をキー入力によって移動させるコンポーネント
    // 引数
    // speed        : 移動速度。省略した場合は5.0f
    // acceleration : 加速度。省略した場合は0.0f
    // acceleration = 0.0f の場合→ speedで設定した速度で一定速度移動
    // acceleration > 0.0f の場合→ 徐々に加速し、speedを最大速度として移動
    // 使用例
    // AddComponent<MoveComponent>();             → 速度5.0f、加速度なし
    // AddComponent<MoveComponent>(10.0f);        → 速度10.0f、加速度なし
    // AddComponent<MoveComponent>(10.0f, 0.2f);  → 最大速度10.0f、加速度0.2f
    MoveComponent(float speed = 5.0f, float acceleration = 0.0f);

    void Update();

    void SetSpeed(float speed);
    void SetAcceleration(float acceleration);

    float GetSpeed() const;
    float GetAcceleration() const;

};