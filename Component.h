#pragma once

class GameObject;

class Component
{
private:

    GameObject* m_Owner = nullptr;

public:

    virtual ~Component() = default;

    void SetOwner(GameObject* owner)
    {
        m_Owner = owner;
    }

protected:

    GameObject* GetOwner()
    {
        return m_Owner;
    }
};