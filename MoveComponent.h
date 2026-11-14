#pragma once

#include "Component.h"
#include "Vector.h"

class MoveComponent : public Component
{
private:

    // 移動させるGameObjectの座標
    Vector2* m_Position;

    // 現在の移動速度
    Vector2 m_Velocity;

    // 最大速度
    float m_MaxSpeed;

    // 加速度
    float m_Acceleration;

public:
// MoveComponent
// 指定した座標をキー入力によって移動させるコンポーネント
// 引数
// position     : 移動させるオブジェクトの座標(Vector2)のアドレス
// speed        : 移動速度。省略した場合は5.0f
// acceleration : 加速度。省略した場合は0.0f
// acceleration = 0.0f の場合→ speedで設定した速度で一定速度移動
// acceleration > 0.0f の場合→ accelerationの値で徐々に加速し、speedを最大速度として移動
// 使用例(&m_PositionはVector2で作っている)
// AddComponent<MoveComponent>(&m_Position);→ 速度5.0f、加速度なし
// AddComponent<MoveComponent>(&m_Position, 10.0f);→ 速度10.0f、加速度なし
// AddComponent<MoveComponent>(&m_Position, 10.0f, 0.2f);→ 最大速度10.0f、加速度0.2f
    MoveComponent(Vector2* position,float speed = 5.0f,float acceleration = 0.0f);

    void Update();

    void SetSpeed(float speed);
    void SetAcceleration(float acceleration);

    float GetSpeed() const;
    float GetAcceleration() const;
};
