#pragma once
#include<string>
#include<vector>
#include<memory>
namespace my_eng {
	//A general object class that is in the scene, every object in view will inherit this class
	class GameObject {
	public:
		virtual ~GameObject() = default;
		virtual void Update(float deltaTime);
		const std::string& GetName() const;
		void SetName(const std::string& name);
		GameObject* GetParent();
		void MarkForDestrcution();
		bool IsAlive() const;

	protected:
		GameObject() = default;

	private:
		std::string my_name;
		GameObject* my_parent = nullptr;
		std::vector<std::unique_ptr<GameObject>> my_children;
		bool my_isAlive = true;

		friend class Scene;
	};
}