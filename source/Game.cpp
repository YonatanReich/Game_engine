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

    std::string vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec3 position;
        layout (location = 1) in vec3 color;

        out vec3 vColor;
        
        uniform mat4 uModel;
        uniform mat4 uView;
        uniform mat4 uProj;
       

        void main()
        {
            vColor = color;
            gl_Position = uProj * uView * uModel * vec4(position, 1.0);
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


    std::vector<float> vertices = {
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f,

        0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f
    };




    std::vector<unsigned int> indices = {
        //Front face
        0,1,2,
        0,2,3,
        //Top face
         4,5,1,
         4,1,0,
         //Right face
         4,0,3,
         4,3,7,
         //Left face
         1,5,6,
         1,6,2,
         //botoom face
         3,2,6,
         3,6,7,
         //Back face
         4,7,6,
         4,6,5

    };

    my_eng::VertexLayout vert_layout;
    //Positions
    vert_layout.elements.push_back({ 0,3,GL_FLOAT,0 });
    //Colors
    vert_layout.elements.push_back({ 1,3,GL_FLOAT,sizeof(float) * 3 });
    vert_layout.stride = sizeof(float) * 6;
    auto mesh = std::make_shared<my_eng::Mesh>(vert_layout, vertices, indices);
    auto material = std::make_shared<my_eng::Material>();
    material->SetShaderProgram(shaderProgram);

    auto objectA = my_scene->CreateGameObject("ObjectA");
    objectA->AddComponent(new my_eng::MeshComponent(material, mesh));
    objectA->SetPos(glm::vec3(0.0f, 2.0f, 0.0f));

    auto objectB = my_scene->CreateGameObject("ObjectB");
    objectB->AddComponent(new my_eng::MeshComponent(material, mesh));
    objectB->SetPos(glm::vec3(0.0f, 2.0f, 2.0f));
    objectB->SetRot(glm::vec3(0.0f, 2.0f, 0.0f));

    auto objectC = my_scene->CreateGameObject("ObjectC");
    objectC->AddComponent(new my_eng::MeshComponent(material, mesh));
    objectC->SetPos(glm::vec3(-2.0f, 0.0f, 0.0f));
    objectC->SetRot(glm::vec3(1.0f, 2.0f, 1.0f));
    objectC->SetScale(glm::vec3(1.5f, 1.5f, 1.5f));



	my_eng::Engine::getInstance().SetScene(my_scene);
	return true;
}

void Game::update(float deltaTime) {
	my_scene->Update(deltaTime);
}

void Game::Destroy(){

}