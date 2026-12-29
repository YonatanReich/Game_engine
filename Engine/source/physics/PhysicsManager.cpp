#include "physics/PhysicsManager.h"
#include <btBulletCollisionCommon.h>
#include <btBulletDynamicsCommon.h>
#include "physics/RigidBody.h"
namespace my_eng {

	PhysicsManager::PhysicsManager() {

	}

	PhysicsManager::~PhysicsManager() {

	}

	void PhysicsManager::Init() {
		my_broadPhase = std::make_unique<btDbvtBroadphase>();
		my_collisionConfig = std::make_unique<btDefaultCollisionConfiguration>();
		my_dispatcher = std::make_unique<btCollisionDispatcher>(my_collisionConfig.get());
		my_solver = std::make_unique<btSequentialImpulseConstraintSolver>();
		my_world = std::make_unique<btDiscreteDynamicsWorld>(
			my_dispatcher.get(), my_broadPhase.get(), my_solver.get(), my_collisionConfig.get()
		);

		my_world->setGravity(btVector3(0, -9.81f, 0));

	}

	void PhysicsManager::Update(float DeltaTime) {
		const btScalar fixedTimeStamp = 1.0f / 60.0f;
		const int maxSubSteps = 4;
		my_world->stepSimulation(DeltaTime, maxSubSteps, fixedTimeStamp);
	}

	btDiscreteDynamicsWorld* PhysicsManager::GetWorld() {
		return my_world.get();
	}

	// Registers a rigid body with the physics world so it gets simulated.
	void PhysicsManager::AddRigidBody(RigidBody* addMe) {
		// Stop if we got a null pointer, or the world wasn't created yet.
		if (!addMe || !my_world) {
			return;
		}
		// Get the Bullet body stored inside our wrapper.
		// The block runs only if that pointer isn't null.
		if (auto rigidBody = addMe->GetBody()) {
			// Give it to Bullet: (body, which group it's in, which groups it can hit)
			my_world->addRigidBody(rigidBody, btBroadphaseProxy::StaticFilter,
				btBroadphaseProxy::AllFilter);
			// Remember on our side that it is now in the world.
			addMe->SetAddedToWorld(true);
		}
	}
	void PhysicsManager::RemoveRigidBody(RigidBody* removeMe) {
		// Stop if we got a null pointer, or the world wasn't created yet.
		if (!removeMe || !my_world) {
			return;
		}
		// Get the Bullet body stored inside our wrapper.
		// The block runs only if that pointer isn't null.
		if (auto rigidBody = removeMe->GetBody()) {
			// Give it to Bullet: (body, which group it's in, which groups it can hit)
			my_world->removeRigidBody(rigidBody);
			// Remember on our side that it is now in the world.
			removeMe->SetAddedToWorld(false);
		}
	}

}