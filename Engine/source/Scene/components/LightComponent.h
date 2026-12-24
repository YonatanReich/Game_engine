#pragma once
#include"Scene/Component.h"
#include <glm/vec3.hpp>
namespace my_eng {
	class LightComponent : public Component {
		COMPONENT(LightComponent)
	public:
		void Update(float deltaTime) override;
		//Color funcs
		void SetColor(glm::vec3 col);
		const glm::vec3 GetColor();

	private:
		glm::vec3 my_color = glm::vec3(1.0f);
	};
}