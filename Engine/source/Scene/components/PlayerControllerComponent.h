#pragma once
#include "Scene/Component.h"
namespace my_eng {
	//This class represents the player, complete with mouse and keyboard controls
	class playerControllerComponent : public Component {
		COMPONENT(playerControllerComponent)
	public:
		void Update(float deltaTime) override;

	private:
		float my_sensitivity = 0.3f; // radians per pixel
		float my_moveSpeed = 0.3f;
	};
}