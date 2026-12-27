#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
//We use this file to store reusable data structs
namespace my_eng {

	struct CameraData {
		glm::mat4 viewMatrix;
		glm::mat4 projMatrix;
		glm::vec3 pos;
	};

	struct LightData {
		glm::vec3 color;
		glm::vec3 pos;
	};

}