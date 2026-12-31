#pragma once
#include<string>
#include<vector>
#include<memory>
#include<glm/vec3.hpp>
#include<glm/mat4x4.hpp>
#include"Scene/Component.h"
#include <glm/gtc/quaternion.hpp>


namespace my_eng {
	//A general object class that is in the scene, every object in view will inherit this class
	class Scene;
	class GameObject {
	public:
		virtual ~GameObject() = default;
		virtual void Update(float deltaTime);
		const std::string& GetName() const;
		void SetName(const std::string& name);
		GameObject* GetParent();
		bool SetParent(GameObject* parent);
		Scene* GetScene();
		void MarkForDestrcution();
		//Component handling
		void AddComponent(Component* component);
		//Check If the component is an acceptable child class of component class
		template<typename T, typename = typename std::enable_if_t<std::is_base_of_v<Component, T>>>
		T* GetComponent(){
			//
			size_t typeId = Component::StaticTypeId<T>();
			for (auto& component : my_components) {
				if (component->GetTypeId() == typeId) {
					return static_cast<T*>(component.get());
				}
			}
			return nullptr;
		}

		GameObject* FindChildByNAme(const std::string& name);
		bool IsAlive() const;

		const glm::vec3& GetPos() const;
		void SetPos(const glm::vec3& pos);
		void SetWorldPos(const glm::vec3& pos);
		glm::vec3 GetWorldPos();
		glm::vec3 GetWorldPosition() const;
		const glm::quat& GetRot() const;
		glm::quat GetWorldRot() const;
		void SetWorldRot(const glm::quat& rot);
		void SetRot(const glm::quat& rot);

		const glm::vec3& GetScale() const;
		void SetScale(const glm::vec3& posscale);

		glm::mat4 GetLocalTransform() const;
		glm::mat4 GetWorldTransform() const;
		static GameObject* LoadGLTF(const std::string& path);

		void SetActive(bool active);
		bool IsActive();




	protected:
		GameObject() = default;

	protected:
		std::string my_name;
		GameObject* my_parent = nullptr;
		std::vector<std::unique_ptr<GameObject>> my_children;
		std::vector<std::unique_ptr<Component>> my_components;
		bool my_isAlive = true;
		glm::vec3 my_position = glm::vec3(0.0f);
		glm::quat my_rotation = glm::vec3(0.0f,0.0f,0.0f);
		glm::vec3 my_scale = glm::vec3(1.0f);
		Scene* my_scene = nullptr;
		bool my_isActive = true;

		friend class Scene;
	};
}