#include "Scene/components/CameraComponent.h"
#include "Scene/GameObject.h"
#include<glm/gtc/matrix_transform.hpp>
namespace my_eng {
	void CameraComponent::Update(float deltaTime) {

	}

	glm::mat4 CameraComponent::GetViewMatrix() const {
		return glm::inverse(my_owner->GetWorldTransform());
	}
	glm::mat4 CameraComponent::GetProjectionMatrix(float aspect) const {
		return glm::perspective(glm::radians(my_fov), aspect, my_nearPlane, my_farPlane);
		
	}

}