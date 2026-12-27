#include "Game.h"
#include<vector>
#include"TestObject.h"

bool Game::Init(){

    auto& fs = my_eng::Engine::getInstance().GetFileSys();

	my_scene = new my_eng::Scene();
    my_eng::Engine::getInstance().SetScene(my_scene);

	auto camera = my_scene->CreateGameObject("Camera");
	camera->AddComponent(new my_eng::CameraComponent());
	camera->SetPos(glm::vec3(0.0f, 0.0f, 2.0f));
	camera->AddComponent(new::my_eng::playerControllerComponent());
	my_scene->SetMainCamera(camera);

    my_scene->CreateGameObject<TestObject>("TestObject");


    


    auto mesh = my_eng::Mesh::Createcube();


    auto material = my_eng::Material::Load("materials/brick.mat");
    auto objectA = my_scene->CreateGameObject("ObjectA");
    objectA->AddComponent(new my_eng::MeshComponent(material, mesh));
    objectA->SetPos(glm::vec3(1.0f, 0.0f, -33.0f));

    auto objectB = my_scene->CreateGameObject("ObjectB");
    objectB->AddComponent(new my_eng::MeshComponent(material, mesh));
    objectB->SetPos(glm::vec3(0.0f, 2.0f, 2.0f));
    objectB->SetRot(glm::vec3(0.0f, 2.0f, 0.0f));

    auto objectC = my_scene->CreateGameObject("ObjectC");
    objectC->AddComponent(new my_eng::MeshComponent(material, mesh));
    objectC->SetPos(glm::vec3(-2.0f, 0.0f, 0.0f));
    objectC->SetRot(glm::vec3(1.0f, 2.0f, 1.0f));
    objectC->SetScale(glm::vec3(1.5f, 1.5f, 1.5f));


    auto suzanneObj = my_eng::GameObject::LoadGLTF("models/suzanne/suzanne.gltf");
    suzanneObj->SetPos(glm::vec3(0.0f, 0.0f, -5.0f));
    auto gun = my_eng::GameObject::LoadGLTF("models/sten_gunmachine_carbine/scene.gltf");
    gun->SetParent(camera);
    gun->SetPos(glm::vec3(0.75f, -0.5f, -0.75f));
    gun->SetScale(glm::vec3(-1.0f, 1.0f, 1.0f));

    if (auto anim = gun->GetComponent<my_eng::AnimationComponent>()) {
        if (auto bullet = gun->FindChildByNAme("bullet_33")) {
            bullet->SetActive(false);
        }
        if (auto fire = gun->FindChildByNAme("BOOM_35")) {
            fire->SetActive(false);
        }
        anim->Play("shoot",false);
    }

    auto light = my_scene->CreateGameObject("Light");
    auto lightComp = new my_eng::LightComponent();
    lightComp->SetColor(glm::vec3(1.0f));
    light->AddComponent(lightComp);
    light->SetPos(glm::vec3(0.0f, 5.0f, 0.0f));

	return true;
}

void Game::update(float deltaTime) {
	my_scene->Update(deltaTime);
}

void Game::Destroy(){

}