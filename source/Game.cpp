#include "Game.h"
#include <iostream>
#include<GLFW/glfw3.h>
#include<vector>
bool Game::Init(){
    std::string vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 position;
        layout (location = 1) in vec3 color;

        out vec3 vColor;
        
        uniform vec2 uOffset;
       

        void main()
        {
            vColor = color;
            gl_Position = vec4(position.x + uOffset.x, position.y + uOffset.y, position.z, 1.0);
        }
    )";

    std::string vertexShaderSourceColorRandomizer = R"(
        #version 330 core
        layout (location = 0) in vec3 position;
        layout (location = 1) in vec3 color;

        out vec3 vColor;
        
        uniform vec2 uOffset;
        uniform float uTime;

        void main()
        {
            vColor = 0.5 + 0.5 * cos(uTime * 1.0 + color * 6.2831 + vec3(0, 2, 4));
            gl_Position = vec4(position.x + uOffset.x, position.y + uOffset.y, position.z, 1.0);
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
    auto shaderProgram2 = graphicsAPI.CreateShaderProgram(vertexShaderSourceColorRandomizer, fragmentShaderSource);
    my_mat.SetShaderProgram(shaderProgram2);
    // Same shader, separate material: grass keeps its own (zero) offset
    my_grassMat.SetShaderProgram(shaderProgram);
    my_grassMat.SetParams("uOffset", 0.0f, 0.0f);

    std::vector<float> vertices = {

        0.25f,0.25f,0.0f, 1.0f, 0.0f, 0.0f,
        -0.25f, 0.25f, 0.0f, 0.0f, 1.0f, 0.0f,
        -0.25f, -0.25f, 0.0f ,0.0f, 0.0f, 1.0f,
        0.25f, -0.25f, 0.0f, 1.0f, 1.0f, 0.0f
    };

    std::vector<float> grass_loc = {
        //  x      y     z       r     g     b
         1.0f, -0.8f, 0.0f,   0.0f, 1.0f, 0.0f,   // 0: top right
        -1.0f, -0.8f, 0.0f,   0.0f, 1.0f, 0.0f,   // 1: top left
        -1.0f, -1.0f,  0.0f,   0.0f, 1.0f, 0.0f,   // 2: bottom left
         1.0f, -1.0f,  0.0f,   0.0f, 1.0f, 0.0f    // 3: bottom right
    };


    std::vector<unsigned int> indices = {
        0,1,2,
        0,2,3
    };

    my_eng::VertexLayout vert_layout;
    //Positions
    vert_layout.elements.push_back({ 0,3,GL_FLOAT,0 });
    //Colors
    vert_layout.elements.push_back({ 1,3,GL_FLOAT,sizeof(float) * 3 });
    vert_layout.stride = sizeof(float) * 6;

    my_mesh = std::make_unique<my_eng::Mesh>(vert_layout, vertices, indices);
    my_grass = std::make_unique<my_eng::Mesh>(vert_layout, grass_loc, indices);



	return true;
}

void Game::update(float deltaTime) {
	auto& input = my_eng::Engine::getInstance().GetInputManager();
	if (input.IsKeyPressed(GLFW_KEY_A)){
        my_offSetX -= 0.001f;
	}
    else if (input.IsKeyPressed(GLFW_KEY_D)) {
        my_offSetX += 0.001f;
    }

    if (input.IsKeyPressed(GLFW_KEY_S)) {
        my_offSetY -= 0.001f;
    }
    else if (input.IsKeyPressed(GLFW_KEY_W)) {
        my_offSetY += 0.001f;
    }
    my_time += deltaTime;
    my_mat.SetParams("uOffset", my_offSetX, my_offSetY);
    my_mat.SetParams("uTime", my_time);
    // Print the player position once per second.
    static float printTimer = 0.0f;
    printTimer += deltaTime;
    if (printTimer >= 1.0f) {
        std::cout << "Current player position is: " << "X: " << my_offSetX << " Y: " << my_offSetY << "\n";
        printTimer = 0.0f;
    }
    auto& renderQueue = my_eng::Engine::getInstance().GetRenderQueue();

    // Grass first so the player draws on top
    my_eng::RenderCommand grassCommand;
    grassCommand.mat = &my_grassMat;
    grassCommand.mesh = my_grass.get();
    renderQueue.Submit(grassCommand);

    my_eng::RenderCommand command;
    command.mat = &my_mat;
    command.mesh = my_mesh.get();
    renderQueue.Submit(command);
}

void Game::Destroy(){

}