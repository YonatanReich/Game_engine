#include "physics/KinematicCharacterController.h"
#include <Engine.h>
#include <btBulletDynamicsCommon.h>
#include <BulletDynamics/Character/btKinematicCharacterController.h>
#include <BulletCollision/CollisionDispatch/btGhostObject.h>


namespace my_eng {
    KinematicCharacterController::KinematicCharacterController(float radius, float height) :
        my_radius(radius), my_height(height)
    {
        // The world owns the simulation: collision objects, broadphase, gravity, stepping.
        auto world = Engine::getInstance().GetPhysicsManager().GetWorld();

        // Y-aligned capsule. "height" is only the distance between the two sphere centers,
        // so the total height is height + 2 * radius.
        auto capsule = new btCapsuleShape(my_radius, my_height);

        // A ghost object has a shape and transform, but no mass or velocity.
        // The "PairCaching" version also remembers which objects its AABB overlaps.
        my_ghost = std::make_unique<btPairCachingGhostObject>();

        // Spawn at y = 2, no rotation. The origin is the capsule's center, not its feet.
        btTransform start;
        start.setIdentity();
        start.setOrigin(btVector3(0.0f, 2.0f, 0.0f));
        my_ghost->setWorldTransform(start);
        my_ghost->setCollisionShape(capsule);

        // Tag it as a character. |= style, so existing flags are kept.
        my_ghost->setCollisionFlags(my_ghost->getCollisionFlags() | btCollisionObject::CF_CHARACTER_OBJECT);

        // Tell the broadphase to forward overlap add/remove events to ghost objects.
        // Without this, the ghost's own overlap list stays empty.
        world->getBroadphase()->getOverlappingPairCache()->setInternalGhostPairCallback(new btGhostPairCallback());

        // Tallest ledge the character can step onto (0.35 m if 1 unit = 1 m).
        const btScalar stepHeight = 0.35f;

        // The movement logic. It sweeps the capsule through the world and moves the ghost.
        my_controller = std::make_unique<btKinematicCharacterController>(my_ghost.get(), capsule, stepHeight);

        // Steepest walkable slope. Bullet's default is 45 degrees.
        my_controller->setMaxSlope(btRadians(50.f));

        // Sets the fall acceleration AND the up direction (opposite of gravity).
        my_controller->setGravity(world->getGravity());
        my_ghost->setWorldTransform(start);
        // Make the ghost collidable. Group: what I am. Mask: what I collide with.
        // Here: a character that hits everything except sensor triggers.
        world->addCollisionObject(my_ghost.get(), btBroadphaseProxy::CharacterFilter,
            btBroadphaseProxy::AllFilter & ~btBroadphaseProxy::SensorTrigger);

        // Have the world update the controller on every simulation step.
        world->addAction(my_controller.get());
    }

    KinematicCharacterController::~KinematicCharacterController() {
        auto world = Engine::getInstance().GetPhysicsManager().GetWorld();

        if (my_controller) {
            world->removeAction(my_controller.get());
        }
        if (my_ghost) {
            world->removeCollisionObject(my_ghost.get());
        }
    }

    glm::vec3 KinematicCharacterController::GetPos() const {
        const auto& pos = my_ghost->getWorldTransform().getOrigin();
        const glm::vec3 offset(0.0f, my_height * 0.5f + my_radius, 0.0f);
        //We return the center of the capsule, gog up to the top and then forward radiusm, to get an accuarate FPV perspective
        return glm::vec3(pos.x(), pos.y(), pos.z()) + offset;
    }

    glm::quat KinematicCharacterController::GetRot() const {
        const auto& rot = my_ghost->getWorldTransform().getOrigin();
        return glm::quat(rot.w(), rot.x(), rot.y(), rot.z());
    }

    void KinematicCharacterController::walk(const glm::vec3& dir) {
        my_controller->setWalkDirection(btVector3(
            btScalar(dir.x),
            btScalar(dir.y),
            btScalar(dir.z)));
    }

    void KinematicCharacterController::jump(const glm::vec3& dir) {
        if (my_controller->onGround()) {
            my_controller->jump(btVector3(
                btScalar(dir.x),
                btScalar(dir.y),
                btScalar(dir.z)));
        }
    }

    bool KinematicCharacterController::OnGround() const {
        return my_controller->onGround();
    }

}