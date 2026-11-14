#pragma once

#include "GameObject.h"
#include "HPComponent.h"
#include "MoveComponent.h"

class Player : public GameObject
{
public:

    Player();
    ~Player();

    void Init();
    void Update();

    void Damage(int damage);

private:

    HPComponent* hp = nullptr;
    MoveComponent* move = nullptr;
};