#include "Game.h"
#include <iostream>
#include<GLFW/glfw3.h>
bool Game::Init(){
	return true;
}

void Game::update(float deltaTime) {
	auto& input = my_eng::Engine::getInstance().GetInputManager();
	if (input.IsKeyPressed(GLFW_KEY_A)){
		std::cout<< "You pressed A" << '\n';
	}
}

void Game::Destroy(){

}