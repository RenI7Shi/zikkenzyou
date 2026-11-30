#pragma once

class GameObject;
class Inspector;   // 前方宣言（DrawInspectorの引数で使うため）

class Component
{
public:
    virtual ~Component() = default;

    // 持ち主のGameObjectを設定する（GameObject側でAddComponentするときに呼ぶ）
    void SetOwner(GameObject* owner) { m_Owner = owner; }

    virtual const char* GetName() const { return "Component"; }
    virtual void DrawInspector(Inspector& inspector) {}

protected:
    // 派生クラス（MoveComponentなど）から持ち主を取得する
    GameObject* GetOwner() { return m_Owner; }

private:
    GameObject* m_Owner = nullptr;   // このComponentを持っているGameObject
};
