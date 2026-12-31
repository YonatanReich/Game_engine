#include "Scene/Scene.h"
#include "Scene/GameObject.h"
#include "Scene/components/LightComponent.h"
#include<string>
#include "Scene/components/MeshComponent.h"
#include "Scene/components/CameraComponent.h"
#include "Scene/components/LightComponent.h"
#include "Scene/components/PhysicsComponent.h"
#include "Scene/components/PlayerControllerComponent.h"
#include "Scene/components/AnimationComponent.h"
#include <Engine.h>
namespace my_eng {

	void Scene::RegisterTypes() {
		AnimationComponent::Register();
		CameraComponent::Register();
		MeshComponent::Register();
		PhysicsComponent::Register();
		PlayerControllerComponent::Register();
		LightComponent::Register();
	}


	void Scene::Update(float deltaTime) {
		for (auto it = my_objects.begin(); it != my_objects.end();) {
			if ((*it)->IsAlive()) {
				(*it)->Update(deltaTime);
				++it;
			}
			else {
				it = my_objects.erase(it);
			}
		}
	}
	void Scene::Clear() {
		my_objects.clear();
	}

	bool Scene::SetParent(GameObject* obj, GameObject* parent) {
		GameObject* cur_parent = obj->GetParent();

		// Already a child of this parent. Without this check, the push_back below
		// would grow the same vector we erase from, leaving the iterator invalid.
		if (parent != nullptr && parent == cur_parent) return false;

		// Walk up from the new parent. Reaching obj means parent is obj or sits
		// below it, so the move would cut that whole branch off in a loop.
		for (GameObject* cur = parent; cur != nullptr; cur = cur->GetParent()) {
			if (cur == obj) return false;
		}

		auto is_obj = [obj](const std::unique_ptr<GameObject>& el) { return el.get() == obj; };

		if (cur_parent != nullptr) {
			auto& siblings = cur_parent->my_children;
			auto it = std::find_if(siblings.begin(), siblings.end(), is_obj);
			if (it == siblings.end()) return false;

			if (parent == nullptr) {
				// Child -> scene root
				my_objects.push_back(std::move(*it));
			}
			else {
				// Child -> child of another object
				parent->my_children.push_back(std::move(*it));
			}
			// The moved-from unique_ptr is now null, so this only removes the empty slot
			siblings.erase(it);
		}
		else {
			// No parent: obj is either at the scene root or newly created
			auto it = std::find_if(my_objects.begin(), my_objects.end(), is_obj);
			bool at_root = it != my_objects.end();

			if (parent == nullptr) {
				// Scene root -> scene root: nothing to do
				if (at_root) return false;
				// New object -> scene root: the scene takes ownership
				my_objects.push_back(std::unique_ptr<GameObject>(obj));
			}
			else if (at_root) {
				// Scene root -> child
				parent->my_children.push_back(std::move(*it));
				my_objects.erase(it);
			}
			else {
				// New object -> child: the parent takes ownership
				parent->my_children.push_back(std::unique_ptr<GameObject>(obj));
			}
		}

		obj->my_parent = parent;
		return true;
	}


	GameObject* Scene::CreateGameObject(const std::string& name, GameObject* parent) {
		auto obj = new GameObject();
		obj->SetName(name);
		obj->my_scene = this;
		SetParent(obj, parent);
		return obj;
	}

	void  Scene::SetMainCamera(GameObject* Camera) {
		my_mainCamera = Camera;
	}
	GameObject* Scene::GetMainCamera(){
		return my_mainCamera;
	}
	//Iterate through all objects, recursively check if they have a light component, and if so
	//grab its color and pos
	std::vector<LightData> Scene::CollectLights(){
		std::vector<LightData> lights;
		for (auto& obj : my_objects) {
			CollectLightRecurse(obj.get(), lights);
		}
		return lights;
	}

	void Scene::CollectLightRecurse(GameObject* obj, std::vector<LightData>& out) {
		if (auto light = obj->GetComponent<LightComponent>()) {
			LightData data;
			data.color = light->GetColor();
			data.pos = obj->GetWorldPosition();
			out.push_back(data);
			for (auto& child : obj->my_children) {
				CollectLightRecurse(child.get(), out);
			}
		}
	}

	std::shared_ptr<Scene> Scene::Load(const std::string& path) {
		//Read file contents
		const std::string contents = Engine::getInstance().GetFileSys().LoadAssetFileText(path);
		if (contents.empty()) {
			return nullptr;
		}

		auto json = nlohmann::json::parse(contents);
		if (json.empty()) {
			return nullptr;
		}
		//Scenes are stored in json (for now)
		auto res = std::make_shared<Scene>();
		const std::string sceneName = json.value("name","noname");
		
		if (json.contains("objects") && json["objects"].is_array()) {
			const auto& objects = json["objects"];
			for (const auto& obj : objects) {
				res->LoadObject(obj, nullptr);
			}
		}
		return res;
	 }

	void Scene::LoadObject(const nlohmann::json& jsonObj, GameObject* parent) {
		const std::string name = jsonObj.value("name", "Object");
		GameObject* GameObj = nullptr;
		if (jsonObj.contains("type")) {
			const std::string type = jsonObj.value("type", "");
		}
		else {
			GameObj = CreateGameObject(name, parent);
		}
		if (!GameObj) {
			return;
		}
		// Read transforms
		if (jsonObj.contains("position")) {
			auto posObj = jsonObj["position"];
			glm::vec3 pos;
			pos.x = posObj.value("x", 0.0f);
			pos.y = posObj.value("y", 0.0f);
			pos.z = posObj.value("z", 0.0f);
			GameObj->SetPos(pos);
		}

		if (jsonObj.contains("rotation")) {
			auto rotObj = jsonObj["rotation"];
			glm::quat rot;
			rot.x = rotObj.value("x", 0.0f);
			rot.y = rotObj.value("y", 0.0f);
			rot.z = rotObj.value("z", 0.0f);
			rot.w = rotObj.value("w", 1.0f);

			GameObj->SetRot(rot);
		}

		if (jsonObj.contains("scale")) {
			auto scaleObj = jsonObj["scale"];
			glm::vec3 scale;
			scale.x = scaleObj.value("x", 0.0f);
			scale.y = scaleObj.value("y", 0.0f);
			scale.z = scaleObj.value("z", 0.0f);
			GameObj->SetScale(scale);
		}

		if (jsonObj.contains("components") && jsonObj["components"].is_array()) {
			const auto& components = jsonObj["components"];
			for (auto& comp : components) {
				const std::string type = comp.value("type", "");
				Component* component = ComponentFactory::GetInstance().CreateComponent(type);
				if (component) {
					component->LoadProperties(comp);
					GameObj->AddComponent(component);
				}
			}
		}
	}




}