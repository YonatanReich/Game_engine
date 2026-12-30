#include "Player.h"
#include <GLFW/glfw3.h>
void Player::Init() {
  
    
   AddComponent(new my_eng::CameraComponent());
   SetPos(glm::vec3(0.0f, 0.0f, 2.0f));
   AddComponent(new::my_eng::playerControllerComponent());

    auto gun = my_eng::GameObject::LoadGLTF("models/sten_gunmachine_carbine/scene.gltf");
    gun->SetParent(this);
    gun->SetPos(glm::vec3(0.75f, -0.5f, -0.75f));
    gun->SetScale(glm::vec3(-1.0f, 1.0f, 1.0f));

    if (auto anim = gun->GetComponent<my_eng::AnimationComponent>()) {
        if (auto bullet = gun->FindChildByNAme("bullet_33")) {
            bullet->SetActive(false);
        }
        if (auto fire = gun->FindChildByNAme("BOOM_35")) {
            fire->SetActive(false);
        }
        anim->Play("shoot", false);
    }
    my_animComp = gun->GetComponent<my_eng::AnimationComponent>();
}
void Player::Update(float deltaTime) {
    my_eng::GameObject::Update(deltaTime);
    auto& input = my_eng::Engine::getInstance().GetInputManager();
    if (input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
        if (my_animComp && !my_animComp->IsPlaying()) {
            my_animComp->Play("shoot", false);
        }
    }
}