#include "Player.h"

Player::Player()
{}

Player::~Player()
{}

void Player::Init()
{
    SetPosition(100.0f, 200.0f);

    hp = AddComponent<HPComponent>();

    // 最大速度5、加速度0.2
    move = AddComponent<MoveComponent>(&m_Position,5.0f,0.2f);
}

void Player::Update()
{
    if (move != nullptr)
    {
        move->Update();
    }
}

void Player::Damage(int damage)
{
    if (hp != nullptr)
    {
        hp->Damage(damage);
    }
}
