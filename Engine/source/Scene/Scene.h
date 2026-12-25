#pragma once
#include "Scene/GameObject.h"
#include<vector>
#include<string>
#include<memory>
#include "Common.h"
namespace my_eng{
	class GameObject;
	class Scene {
	public:
		void Update(float deltaTime);
		void Clear();
		GameObject* CreateGameObject(const std::string& name, GameObject* parent = nullptr);
		bool SetParent(GameObject* obj, GameObject* parent);
		void SetMainCamera(GameObject* Camera);
		GameObject* GetMainCamera();
		template<typename T, typename = typename std::enable_if_t<std::is_base_of_v<GameObject,T>>>
		T* CreateGameObject(const std::string& name, GameObject* parent = nullptr) {
			auto obj = new T();
			obj->SetName(name);
			obj->my_scene = this;
			SetParent(obj, parent);
			return obj;
		}

		std::vector<LightData> CollectLights();

	private:
		void CollectLightRecurse(GameObject* obj, std::vector<LightData>& out);


	private:
		std::vector<std::unique_ptr<GameObject>> my_objects;
		GameObject* my_mainCamera = nullptr;

};
}