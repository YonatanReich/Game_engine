#pragma once
#include <glm/vec3.hpp>
class btCollisionShape;

namespace my_eng {
	//Collider class, defines possible collision shapes for objects
	class Collider {
	public:
		virtual ~Collider();
		btCollisionShape* Getshape();

	protected:
		btCollisionShape* my_shape = nullptr;
	};

	class BoxCollider : public Collider {
	public:
		BoxCollider(const glm::vec3& extents);
	};

	class SphereCollider : public Collider {
	public:
		SphereCollider(float radius);
	};

	class CapsuleCollider : public Collider {
	public:
		CapsuleCollider(float radius, float height);
	};
}