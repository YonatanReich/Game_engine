#include "Game.h"
#include <iostream>
#include<GLFW/glfw3.h>
#include<vector>
#include"TestObject.h"
bool Game::Init(){
	my_scene = new my_eng::Scene();
	auto camera = my_scene->CreateGameObject("Camera");
	camera->AddComponent(new my_eng::CameraComponent());
	camera->SetPos(glm::vec3(0.0f, 0.0f, 2.0f));
	camera->AddComponent(new::my_eng::playerControllerComponent());
	my_scene->SetMainCamera(camera);

    my_scene->CreateGameObject<TestObject>("TestObject");
	my_eng::Engine::getInstance().SetScene(my_scene);
	return true;
}

void Game::update(float deltaTime) {
	my_scene->Update(deltaTime);
}

void Game::Destroy(){

}