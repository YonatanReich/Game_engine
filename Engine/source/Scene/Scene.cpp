#include "Scene/Scene.h"
#include "Scene/GameObject.h"
#include<string>

namespace my_eng {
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

	void Scene::SetParent(GameObject* obj, GameObject* parent) {
		bool result = false;
		auto cur_parent = obj->GetParent();

		//The object is a root levle object
		if (parent == nullptr) {
			//The object has a parent, so we need to remove ourselves as a child
			if (cur_parent != nullptr) {
				auto it = std::find_if(cur_parent->my_children.begin()
					, cur_parent->my_children.end(), [obj](const std::unique_ptr<GameObject>& el) {
						return el.get() == obj;
					}
				);
				//We found the current parent, and need to transfer ownership of resources to the scene, as unique pointer cannot be copied
				if (it != cur_parent->my_children.end()) {
					my_objects.push_back(std::move(*it));
					obj->my_parent = nullptr;
					cur_parent->my_children.erase(it);
					result = true;
				}
			
			}
			//The object has no parent, either because it is in the scene root level, or it has just been created
			else {
				auto it = std::find_if(my_objects.begin()
					, my_objects.end(), [obj](const std::unique_ptr<GameObject>& el) {
						return el.get() == obj;
					}
				);
			}

		}
	}


	GameObject* Scene::CreateGameObject(const std::string& name, GameObject* parent) {
		auto obj = new GameObject();
		obj->SetName(name);
		SetParent(obj, parent);
		return obj;
	}
}