#pragma once
#include "Scene/Component.h"
#include "physics/RigidBody.h"
#include <memory>
namespace my_eng {
	class PhysicsComponent : public Component {
		COMPONENT(PhysicsComponent)
	public:
		PhysicsComponent() = default;
		PhysicsComponent(const std::shared_ptr<RigidBody>& body);

		void Init() override;
		void Update(float deltaTime) override;

		void SetRigidBody(const std::shared_ptr<RigidBody>& body);

	private:
		std::shared_ptr<RigidBody> my_rigidBody;

	};
}