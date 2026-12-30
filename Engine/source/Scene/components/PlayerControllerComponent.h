#pragma once
#include "Scene/Component.h"
#include <physics/KinematicCharacterController.h>
#include <memory>
namespace my_eng {
	//This class represents the player, complete with mouse and keyboard controls
	class playerControllerComponent : public Component {
		COMPONENT(playerControllerComponent)
	public:
		void Update(float deltaTime) override;
		void Init() override;
	private:
		float my_sensitivity = 0.1f; // degrees per pixel
		float my_moveSpeed = 0.05f;
		float my_xRot = 0.0f;
		float my_yRot = 0.0f;
		std::unique_ptr<KinematicCharacterController> my_kinematicController;
	};
}