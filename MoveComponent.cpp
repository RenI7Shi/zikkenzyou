#include "MoveComponent.h"

#include <Windows.h>
#include <algorithm>

MoveComponent::MoveComponent(Vector2* position,float speed,float acceleration): m_Position(position),m_MaxSpeed(speed),m_Acceleration(acceleration)
{
    m_Velocity.x = 0.0f;
    m_Velocity.y = 0.0f;
}

void MoveComponent::Update()
{
    if (m_Position == nullptr)
    {
        return;
    }

    // 入力方向
    Vector2 direction;

    direction.x = 0.0f;
    direction.y = 0.0f;


    // 右
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
    {
        direction.x += 1.0f;
    }

    // 左
    if (GetAsyncKeyState(VK_LEFT) & 0x8000)
    {
        direction.x -= 1.0f;
    }

    // 上
    if (GetAsyncKeyState(VK_UP) & 0x8000)
    {
        direction.y -= 1.0f;
    }

    // 下
    if (GetAsyncKeyState(VK_DOWN) & 0x8000)
    {
        direction.y += 1.0f;
    }


    // =========================
    // 加速度が設定されている場合
    // =========================
    if (m_Acceleration > 0.0f)
    {
        // 横方向
        if (direction.x != 0.0f)
        {
            m_Velocity.x += direction.x * m_Acceleration;

            m_Velocity.x = std::clamp(
                m_Velocity.x,
                -m_MaxSpeed,
                m_MaxSpeed
            );
        }
        else
        {
            m_Velocity.x = 0.0f;
        }


        // 縦方向
        if (direction.y != 0.0f)
        {
            m_Velocity.y += direction.y * m_Acceleration;

            m_Velocity.y = std::clamp(
                m_Velocity.y,
                -m_MaxSpeed,
                m_MaxSpeed
            );
        }
        else
        {
            m_Velocity.y = 0.0f;
        }
    }

    // =========================
    // 加速度が設定されていない場合
    // =========================
    else
    {
        m_Velocity.x = direction.x * m_MaxSpeed;
        m_Velocity.y = direction.y * m_MaxSpeed;
    }


    // 座標を更新
    m_Position->x += m_Velocity.x;
    m_Position->y += m_Velocity.y;
}

void MoveComponent::SetSpeed(float speed)
{
    m_MaxSpeed = speed;
}

void MoveComponent::SetAcceleration(float acceleration)
{
    m_Acceleration = acceleration;
}

float MoveComponent::GetSpeed() const
{
    return m_MaxSpeed;
}

float MoveComponent::GetAcceleration() const
{
    return m_Acceleration;
}