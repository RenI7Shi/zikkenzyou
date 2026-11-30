#pragma once

class GameObject;
class Inspector;   // ★追加（前方宣言）

class Component
{
    // ...今のまま...
protected:
GameObject* GetOwner() { return m_Owner; }public:

public:
    virtual const char* GetName() const { return "Component"; }
    virtual void DrawInspector(Inspector& inspector) {}   // ★引数を追加
};