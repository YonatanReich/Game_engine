#pragma once
#include "Scene/GameObject.h"
#include<vector>
#include<string>
#include<memory>
#include "Common.h"
#include <nlohmann/json.hpp>
namespace my_eng{
	class GameObject;
	class Scene {
	public:
		static void RegisterTypes();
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

		static std::shared_ptr<Scene> Load(const std::string& path);

	private:
		void CollectLightRecurse(GameObject* obj, std::vector<LightData>& out);
		void LoadObject(const nlohmann::json& jsonObj, GameObject* parent);

	private:
		std::vector<std::unique_ptr<GameObject>> my_objects;
		GameObject* my_mainCamera = nullptr;

};
}