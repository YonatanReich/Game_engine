#include "Scene/GameObject.h"

namespace my_eng{
		void GameObject::Update(float deltaTime) {
			for (auto it = my_children.begin(); it != my_children.end();) {
				if ((*it)->IsAlive()) {
					(*it)->Update(deltaTime);
					++it;
				}
				else {
					it = my_children.erase(it);
				}
			}
          }
		const std::string& GameObject::GetName() const {
			return my_name;
			
		}
		void GameObject::SetName(const std::string& name) {
			my_name = name;
		}
		GameObject* GameObject::GetParent() {
			return my_parent;
		}
		void GameObject::MarkForDestrcution() {
			my_isAlive = false;
		}
		bool GameObject::IsAlive() const {
			return my_isAlive;
		}
}