#include "physics/Collider.h"
#include <btBulletCollisionCommon.h>
namespace my_eng {

	Collider::~Collider() {
		if (my_shape) {
			delete my_shape;
		}
	}
	btCollisionShape* Collider::Getshape() {
		return my_shape;
	}

	BoxCollider::BoxCollider(const glm::vec3& extents) {
		glm::vec3 halfExtents = extents * 0.5f;
		my_shape = new btBoxShape(btVector3(halfExtents.x, halfExtents.y, halfExtents.z));
	}

	SphereCollider::SphereCollider(float radius) {
		my_shape = new btSphereShape(radius);
	}

	CapsuleCollider::CapsuleCollider(float radius, float height) {
		my_shape = new btCapsuleShape(radius, height);
	}

}