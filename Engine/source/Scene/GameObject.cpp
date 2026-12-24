#include "Scene/GameObject.h"
#include<glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
namespace my_eng{
		void GameObject::Update(float deltaTime) {

			for(auto& component : my_components) {
				component->Update(deltaTime);
			}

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
		//Add a component to the game object, and make the game object its owner
		void GameObject::AddComponent(Component* component){
			my_components.emplace_back(component);
			component->my_owner = this;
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

		const glm::vec3& GameObject::GetPos() const {
			return my_position;
		}
		void GameObject::SetPos(const glm::vec3& pos) {
			my_position = pos;
		}

		const glm::quat& GameObject::GetRot() const {
			return my_rotation;
		}
		void GameObject::SetRot(const glm::quat& rot) {
			my_rotation = rot;
		}

		const glm::vec3& GameObject::GetScale() const {
			return my_scale;
		}
		void GameObject::SetScale(const glm::vec3& scale) {
			my_scale = scale;
		}

		glm::mat4 GameObject::GetLocalTransform() const {
			glm::mat4 mat = glm::mat4(1.0f);
			//Apply translation
			mat = glm::translate(mat, my_position);
			//Apply rotation
			mat = mat * glm::mat4_cast(my_rotation);

			//Scale

			mat = glm::scale(mat, my_scale);
			return mat;
		}
		glm::mat4 GameObject::GetWorldTransform() const {
			if (my_parent) {
				return my_parent->GetWorldTransform() * GetLocalTransform();
			}
			else {
				return GetLocalTransform();
			}
		}

		// Returns this object's origin in world space, including all parent transforms.
		glm::vec3 GameObject::GetWorldPosition() const {
			// The object's own origin is (0, 0, 0) in local space.
			// w = 1 marks it as a point, so the matrix's translation applies to it.
			glm::vec4 hom = GetWorldTransform() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

			// Convert from homogeneous (x, y, z, w) back to 3D: drop w, then divide by it.
			return glm::vec3(hom) / hom.w;
		}


}