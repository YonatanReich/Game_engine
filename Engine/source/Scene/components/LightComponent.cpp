#include "Scene/components/LightComponent.h"

namespace my_eng {

	void LightComponent::Update(float deltaTime) {
	}

	void LightComponent::SetColor(glm::vec3 col) {
		my_color = col;
	}
	const glm::vec3 LightComponent::GetColor() {
		return my_color;
	}

}