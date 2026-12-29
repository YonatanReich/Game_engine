#include "physics/RigidBody.h"
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>
#include "Engine.h"
namespace my_eng {

	RigidBody::RigidBody(BodyType type, const std::shared_ptr<Collider>& collider, float mass, float fric) :
		my_type(type), my_collider(collider), my_mass(mass), my_friction(fric)
	{
		//if the collider is not set, there cant be a rigidbody (nothing defines the boundaries)
		if (!collider) {
			return;
		}

		btVector3 inertia(0, 0, 0);
		if (my_type == BodyType::Dynamic && mass > 0.0f && my_collider->Getshape()) {
			my_collider->Getshape()->calculateLocalInertia(btScalar(mass), inertia);
		}
		btTransform transform;
		transform.setIdentity();
		btDefaultMotionState* motionState = new btDefaultMotionState(transform);

		btRigidBody::btRigidBodyConstructionInfo info(
			(my_type == BodyType::Dynamic) ? btScalar(mass) : btScalar(0), motionState, my_collider->Getshape(), inertia
		);

		my_body = std::make_unique<btRigidBody>(info);
		my_body->setFriction(fric);

		if (my_type == BodyType::Kinematic){
			my_body->setCollisionFlags(my_body->getCollisionFlags() | btCollisionObject::CF_KINEMATIC_OBJECT);
			my_body->setActivationState(DISABLE_DEACTIVATION);
			}
	}


	RigidBody::~RigidBody() {
		if (my_addedToWorld) {
			Engine::getInstance().GetPhysicsManager().RemoveRigidBody(this);
		}
	}

	btRigidBody* RigidBody::GetBody() {
		return my_body.get();
	}

	void RigidBody::SetAddedToWorld(bool added) {
		my_addedToWorld = added;
	}

	bool RigidBody::IsAddedToWorld() {
		return my_addedToWorld;
	}

	BodyType RigidBody::GetType() {
		return my_type;
	}

	void RigidBody::SetPos(const glm::vec3& pos) {
		if (!my_body) {
			return;
		}
		auto& tr = my_body->getWorldTransform();
		tr.setOrigin(btVector3(btScalar(pos.x), btScalar(pos.y), btScalar(pos.z)));
		if (my_body->getMotionState()) {
			my_body->getMotionState()->setWorldTransform(tr);
		}
		my_body->setWorldTransform(tr);
	}

	glm::vec3 RigidBody::GetPos() {
		const auto& pos = my_body->getWorldTransform().getOrigin();
		return glm::vec3(pos.x(), pos.y(), pos.z());
	}

	void RigidBody::SetRot(const glm::quat& rot) {
		if (!my_body) {
			return;
		}
		auto& tr = my_body->getWorldTransform();
		tr.setRotation(btQuaternion(btScalar(rot.x), btScalar(rot.y), btScalar(rot.z),btScalar(rot.w)));
		if (my_body->getMotionState()) {
			my_body->getMotionState()->setWorldTransform(tr);
		}
		my_body->setWorldTransform(tr);
	}

	glm::quat RigidBody::GetRot() {
		const auto& rot = my_body->getWorldTransform().getRotation();
		return glm::quat(rot.w(), rot.x(), rot.y(), rot.z());

	}
}