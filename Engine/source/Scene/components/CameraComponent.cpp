#include "Scene/components/CameraComponent.h"
#include "Scene/GameObject.h"
#include<glm/gtc/matrix_transform.hpp>
namespace my_eng {
	void CameraComponent::Update(float deltaTime) {

	}

	glm::mat4 CameraComponent::GetViewMatrix() const {
		glm::mat4 mat = glm::mat4(1.0f);
		mat = glm::mat4_cast(my_owner->GetRot());
		mat = glm::translate(mat, my_owner->GetPos());
		mat[3] = glm::vec4(my_owner->GetPos(), 1.0f);
		
		if (my_owner->GetParent()) {
			mat = my_owner->GetParent()->GetWorldTransform() * mat;
		}
		return glm::inverse(mat);
	}
	glm::mat4 CameraComponent::GetProjectionMatrix(float aspect) const {
		return glm::perspective(glm::radians(my_fov), aspect, my_nearPlane, my_farPlane);
		
	}

}