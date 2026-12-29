#pragma once

namespace my_eng {
	class GameObject;
	class Component {
	public:
		virtual ~Component() = default;
		virtual void Update(float deltaTime) = 0;
		virtual void Init() {} // called by GameObject::AddComponent once the owner is set
		virtual size_t GetTypeId() const = 0;
		GameObject* GetOwner();

		template<typename T>
		static size_t StaticTypeId() {
			static size_t typeId = nextId++;
			return typeId;
		}

	protected:
		GameObject* my_owner = nullptr;
		friend class GameObject;

	private:
		//Unique identifer for component child classes
		static size_t nextId;
	};

#define COMPONENT(ComponentClass) \
public: \
static size_t TypeId() {return Component::StaticTypeId<ComponentClass>();} \
size_t GetTypeId() const override {return TypeId(); }

}