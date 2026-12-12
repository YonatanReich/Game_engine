#include "Game.h"
#include <iostream>
#include<GLFW/glfw3.h>
bool Game::Init(){
    std::string vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 position;
        layout (location = 1) in vec3 color;

        out vec3 vColor;

        void main()
        {
            vColor = color;
            gl_Position = vec4(position.x, position.y, position.z, 1.0);
        }
    )";

    std::string fragmentShaderSource = R"(
        #version 330 core
        out vec4 FragColor;

        in vec3 vColor;

        void main()
        {
            FragColor = vec4(vColor, 1.0);
        }
    )";

    auto& graphicsAPI = my_eng::Engine::getInstance().GetGraphicsAPI();
    auto shaderProgram = graphicsAPI.CreateShaderProgram(vertexShaderSource, fragmentShaderSource);
    my_mat.SetShaderProgram(shaderProgram);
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