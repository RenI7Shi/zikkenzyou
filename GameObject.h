#pragma once

#include <vector>
#include <utility>
#include "Vector.h"
#include "Component.h"
#include <string>

class Inspector;
class GameObject
{
private:

	std::vector<Component*> m_Components;
protected:

	Vector2 m_Position;
	std::string m_Name = "GameObject";
public:

	GameObject();
	virtual ~GameObject();

	// 座標を直接設定する
	void SetPosition(float x, float y);
	// 座標を取得
	Vector2 GetPosition() const
	{
		return m_Position;
	}

	float GetX() const;
	float GetY() const;


	const std::string& GetName() const { return m_Name; }
	virtual void DrawInspector(Inspector& inspector);
	// コンポーネントを追加
	// Args&&... argsは可変長テンプレート引数(引数の型をいくつでも受け取れる)
	// この...をパラメータパックと呼びます。
	// & は参照
	// && は右辺値参照:一時的な値を効率よく扱うときによく使われます
	// std::forward<Args>(args)...は引数をそのまま渡す.受け取った引数の性質をできるだけ維持したまま、次のコンストラクタへ渡す」ということをしています。これが** 完全転送（Perfect Forwarding）** です。
	//
	// コンポーネントを追加する
	template<class T, class... Args>
	T* AddComponent(Args&&... args)
	{
		T* component =
			new T(std::forward<Args>(args)...);

		// このGameObjectを所有者として設定
		component->SetOwner(this);

		m_Components.push_back(component);

		return component;
	}


	// コンポーネントを取得する
	template<class T>
	T* GetComponent()
	{
		for (Component* component : m_Components)
		{
			T* result = dynamic_cast<T*>(component);

			if (result != nullptr)
			{
				return result;
			}
		}

		return nullptr;
	}
};
