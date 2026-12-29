#pragma once
#include <memory>

// Classes from the "Bullet Physics" library
class btBroadphaseInterface;
class btDefaultCollisionConfiguration;
class btCollisionDispatcher;
class btSequentialImpulseConstraintSolver;
class btDiscreteDynamicsWorld;

namespace my_eng {
	// Owns the physics world and moves it forward every frame.
	class RigidBody;
	class PhysicsManager {
	public:
		PhysicsManager();
		~PhysicsManager(); 

		// Creates the parts below and the world. Call once at startup.
		void Init();

		// Moves the simulation forward. DeltaTime = seconds since last frame.
		void Update(float DeltaTime);

		void AddRigidBody(RigidBody* addMe);
		void RemoveRigidBody(RigidBody* removeMe);

		// Gives access to the world, e.g. to add objects to it.
		// The caller must NOT delete it: PhysicsManager owns it.
		// Returns nullptr until Init() has run.
		btDiscreteDynamicsWorld* GetWorld();

	private:
		// The order matters: C++ destroys members from bottom to top,
		// so the world goes first, before the parts it uses.

		// Quick first check: which objects are close enough to maybe touch?
		std::unique_ptr<btBroadphaseInterface> my_broadPhase;

		// Settings: which collision method to use for each pair of shapes
		std::unique_ptr<btDefaultCollisionConfiguration> my_collisionConfig;

		// Exact check: do those close pairs really touch, and where?
		std::unique_ptr<btCollisionDispatcher> my_dispatcher;

		// Response: how should touching objects push apart and bounce?
		std::unique_ptr<btSequentialImpulseConstraintSolver> my_solver;

		// The simulation itself: holds all physics objects and gravity,
		// and uses the four parts above
		std::unique_ptr<btDiscreteDynamicsWorld> my_world;
	};
}