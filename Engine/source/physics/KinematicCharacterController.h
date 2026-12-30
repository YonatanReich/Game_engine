#pragma once                        
#include <memory>                   
#include <glm/glm.hpp>              
#include <glm/gtc/quaternion.hpp>   

class btPairCachingGhostObject;
class btKinematicCharacterController;

namespace my_eng {
    class KinematicCharacterController {
    public:
       
        KinematicCharacterController(float radius, float height);
        
        ~KinematicCharacterController();

        glm::vec3 GetPos() const;   // Where the character is
        glm::quat GetRot() const;   // Which way it's rotated

        void walk(const glm::vec3& dir);  // Set the walking movement
        void jump(const glm::vec3& dir);  // Jump in this direction
        bool OnGround() const;            

    private:
        float my_height = 1.2f;     // Default sizes
        float my_radius = 0.4f;

        // Detects what the character touches.
        std::unique_ptr<btPairCachingGhostObject> my_ghost;
        // Moves the ghost: walking, jumping, gravity, steps.
        std::unique_ptr<btKinematicCharacterController> my_controller;
    };
}