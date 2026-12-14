#pragma once
#include "Scene/GameObject.h"
#include<vector>
#include<string>
#include<memory>
namespace my_eng{
	class GameObject;
	class Scene {
	public:
		void Update(float deltaTime);
		void Clear();
		GameObject* CreateGameObject(const std::string& name, GameObject* parent = nullptr);
		void SetParent(GameObject* obj, GameObject* parent);
		template<typename T, typename = typename std::enable_if_t<std::is_base_of_v<GameObject,T>>>
		T* CreateGameObject(const std::string& name, GameObject* parent = nullptr) {
			auto obj = new T();
			obj->SetName(name);
			SetParent(obj, parent);
			return obj;
		}


	private:
		std::vector<std::unique_ptr<GameObject>> my_objects;
};
}