#include "Scene/components/PlayerControllerComponent.h"
#include "input/InputManager.h"
#include "Engine.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec4.hpp>
namespace my_eng {
	//Update the player character movement and rotation
	void playerControllerComponent::Update(float deltaTime){
		auto& inputManager = Engine::getInstance().GetInputManager();
		auto rot = my_owner->GetRot();
		if (inputManager.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
			const auto& oldPos = inputManager.GetMousePosOld();
			const auto& newPos = inputManager.GetMousePosNew();
			float deltaX = newPos.x - oldPos.x;
			float deltaY = newPos.y - oldPos.y;

			// rotation around Y axis
			float yAngle = -deltaX * my_sensitivity * deltaTime;
			glm::quat yRot = glm::angleAxis(yAngle, glm::vec3(0.0f, 1.0f, 0.0f));
			
			// Rotation around X axis
			float XAngle = -deltaY * my_sensitivity * deltaTime;
			glm::vec3 right = rot * glm::vec3(1.0f, 0.0f, 0.0f);
			glm::quat xRot = glm::angleAxis(XAngle, right);
			
			glm::quat deltaRot = yRot * xRot;
			rot = glm::normalize(deltaRot * rot);
	
			my_owner->SetRot(rot);
		}

		
		
		//work out which way the camera is facing after it has been rotated
		glm::vec3 front = rot * glm::vec3(0.0f,0.0f,-1.0f);

		glm::vec3 right = rot * glm::vec3(1.0f, 0.0f, 0.0f);

		auto pos = my_owner->GetPos();
        //Left/ right Movement
		if (inputManager.IsKeyPressed(GLFW_KEY_A)) {
			pos -= right * my_moveSpeed * deltaTime;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_D)) {
			pos += right * my_moveSpeed * deltaTime;
		}

		if (inputManager.IsKeyPressed(GLFW_KEY_S)) {
			pos -= front * my_moveSpeed * deltaTime;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_W)) {
			pos += front * my_moveSpeed * deltaTime;
		}
		my_owner->SetPos(pos);

	}

}