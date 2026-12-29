#include "Scene/components/PhysicsComponent.h"
#include "Scene/GameObject.h"
#include <Engine.h>
namespace my_eng {

	PhysicsComponent::PhysicsComponent(const std::shared_ptr<RigidBody>& body) :
		my_rigidBody(body)
	{}

	void PhysicsComponent::Init() {
		if (!my_rigidBody) {
			return;
		}
		const auto pos = my_owner->GetWorldPosition();
		const auto rot = my_owner->GetRot();

		my_rigidBody->SetPos(pos);
		my_rigidBody->SetRot(rot);

		Engine::getInstance().GetPhysicsManager().AddRigidBody(my_rigidBody.get());
	}
	void PhysicsComponent::Update(float deltaTime) {
		if (!my_rigidBody) {
			return;
		}
		if (my_rigidBody->GetType() == BodyType::Dynamic) {
			my_owner->SetPos(my_rigidBody->GetPos());
			my_owner->SetRot(my_rigidBody->GetRot());
		}

	}


}