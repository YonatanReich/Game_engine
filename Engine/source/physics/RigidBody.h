#pragma once
#include <memory>
#include "physics/Collider.h"
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
class btRigidBody;
namespace my_eng {
	class Collider;
	enum class BodyType {
		Static, //For Non moving objects
		Dynamic, // For Free moving objects
		Kinematic //Scripted / controlled moving objects
	};

	class RigidBody {
	public:
		RigidBody(BodyType type, const std::shared_ptr<Collider>& collider, float mass, float fric);
		~RigidBody();
		btRigidBody* GetBody();
		void SetAddedToWorld(bool added);
		bool IsAddedToWorld();

		BodyType GetType();
		
		void SetPos(const glm::vec3& pos);
		glm::vec3 GetPos();
		void SetRot(const glm::quat& rot);
		glm::quat GetRot();

	private:
		std::unique_ptr<btRigidBody> my_body;
		BodyType my_type = BodyType::Static;
		std::shared_ptr<Collider> my_collider;
		float my_mass = 0.0f;
		float my_friction = 0.5f;
		bool my_addedToWorld = false;
	};
}