#include "Scene/components/PlayerControllerComponent.h"
#include "input/InputManager.h"
#include "Engine.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec4.hpp>
namespace my_eng {

	void playerControllerComponent::Init() {
		my_kinematicController = std::make_unique<KinematicCharacterController>(0.4f,10.2f);
	}

	//Update the player character movement and rotation
	void playerControllerComponent::Update(float deltaTime){
		auto& inputManager = Engine::getInstance().GetInputManager();
		auto rot = my_owner->GetRot();
		if (inputManager.IsMousePosChanged()) {

			const auto& oldPos = inputManager.GetMousePosOld();
			const auto& newPos = inputManager.GetMousePosNew();

			float deltaX = newPos.x - oldPos.x;
			float deltaY = newPos.y - oldPos.y;

			// rotation around Y axis
			float yAngle = -deltaX * my_sensitivity;
			my_yRot += yAngle;
			glm::quat yRot = glm::angleAxis(glm::radians(my_yRot), glm::vec3(0.0f, 1.0f, 0.0f));
			
			// Rotation around X axis
			float XAngle = -deltaY * my_sensitivity;
			my_xRot += XAngle;
			my_xRot = std::clamp(my_xRot, -89.0f, 89.0f);
			glm::quat xRot = glm::angleAxis(glm::radians(my_xRot), glm::vec3(1.0f, 0.0f, 0.0f));
			
			rot = glm::normalize(yRot * xRot);
	
			my_owner->SetRot(rot);
		}

		
		
		//work out which way the camera is facing after it has been rotated
		glm::vec3 front = rot * glm::vec3(0.0f,0.0f,-1.0f);

		glm::vec3 right = rot * glm::vec3(1.0f, 0.0f, 0.0f);

		glm::vec3 move(0.0f);
        //Left/ right Movement
		if (inputManager.IsKeyPressed(GLFW_KEY_A)) {
			move -= right;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_D)) {
			move += right;
		}

		if (inputManager.IsKeyPressed(GLFW_KEY_S)) {
			move -= front;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_W)) {
			move += front;
		}

		if (inputManager.IsKeyPressed(GLFW_KEY_SPACE)) {
			my_kinematicController->jump(glm::vec3(0.0f, 5.0f, 0.0f));
		}

		//So walking diagonally isnt faster than walking straight
		if (glm::dot(move, move) > 0) {
			move = glm::normalize(move);
		}
		my_kinematicController->walk(move * my_moveSpeed);
		my_owner->SetPos(my_kinematicController->GetPos());
	}

}