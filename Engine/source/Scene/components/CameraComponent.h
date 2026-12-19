#pragma once
#include<glm/mat4x4.hpp>
#include "Scene/Component.h"
namespace my_eng {
	class CameraComponent : public Component {
		COMPONENT(CameraComponent)
	public:
		void Update(float deltaTime) override;
		glm::mat4 GetViewMatrix() const;
		glm::mat4 GetProjectionMatrix(float aspect) const;

	private:
		float my_fov = 60.f;
		float my_nearPlane = 0.1f;
		float my_farPlane = 1000.0f;
	};
};