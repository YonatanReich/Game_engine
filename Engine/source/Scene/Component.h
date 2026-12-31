#pragma once
#include <string>
#include <unordered_map>
#include <nlohmann/json.hpp>
namespace my_eng {
	class GameObject;
	class Component {
	public:
		virtual ~Component() = default;
		virtual void LoadProperties(const nlohmann::json& json);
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

	class ComponentCreatorBase {
	public:
		virtual Component* CreateComponent() = 0;
		virtual ~ComponentCreatorBase() = default;
	};

	template<typename T>
	class ComponentCrator : public ComponentCreatorBase {
	public:
		Component* CreateComponent() override {
			return new T();
		}
	};

	class ComponentFactory {
	public:
		static ComponentFactory& GetInstance();

		//Registering objects
		template<typename T>
		void RegisterComponent(const std::string& name) {
			my_creators.emplace(name, std::make_unique<ComponentCrator<T>>);
		}

		Component* CreateComponent(const std::string& name) {
			auto it = my_creators.find(name);
			if (it != my_creators.end()) {
				return it->second->CreateComponent();
			}
			return nullptr;
		}

	    

	private:
		std::unordered_map<std::string, std::unique_ptr<ComponentCreatorBase>> my_creators;
	};

#define COMPONENT(ComponentClass) \
public: \
static size_t TypeId() {return Component::StaticTypeId<ComponentClass>();} \
size_t GetTypeId() const override {return TypeId(); } \
static void Register() { my_eng::ComponentFactory::GetInstance().RegisterComponent<ComponentClass>(std::string(#ComponentClass));}

}