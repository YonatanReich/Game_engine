#include "Game.h"
#include<vector>
#include"TestObject.h"

bool Game::Init(){

    auto& fs = my_eng::Engine::getInstance().GetFileSys();

	my_scene = new my_eng::Scene();
	auto camera = my_scene->CreateGameObject("Camera");
	camera->AddComponent(new my_eng::CameraComponent());
	camera->SetPos(glm::vec3(0.0f, 0.0f, 2.0f));
	camera->AddComponent(new::my_eng::playerControllerComponent());
	my_scene->SetMainCamera(camera);

    my_scene->CreateGameObject<TestObject>("TestObject");


    


    std::vector<float> vertices = {
        //Front face
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        //Top face
        0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        //Right face
        0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        //left face
        -0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,
        -0.5f, -0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        //Bottom face
         0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        //Back face
        -0.5f, 0.5f,-0.5f, 1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    };




    std::vector<unsigned int> indices = {
        //Front face
        0,1,2,
        0,2,3,
        //Top face
         4,5,6,
         4,6,7,
         //Right face
         8,9,10,
         8,10,11,
         //Left face
         12,13,14,
         12,14,15,
         //botoom face
         16,17,18,
         16,18,19,
         //Back face
         20,21,22,
         20,22,23

    };

    my_eng::VertexLayout vert_layout;
    //Positions
    vert_layout.elements.push_back({ 0,3,GL_FLOAT,0 });
    //Colors
    vert_layout.elements.push_back({ 1,3,GL_FLOAT,sizeof(float) * 3 });
    //UV
    vert_layout.elements.push_back({ 2,2,GL_FLOAT,sizeof(float) * 6 });
    vert_layout.stride = sizeof(float) * 8;
    auto mesh = std::make_shared<my_eng::Mesh>(vert_layout, vertices, indices);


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

    auto suzanneMesh = my_eng::Mesh::Load("models/suzanne.gltf");
    auto suzanneMat = my_eng::Material::Load("materials/suzanne.mat");
    auto suzanneObj = my_scene->CreateGameObject("suzanne");
    suzanneObj->AddComponent(new my_eng::MeshComponent(suzanneMat,suzanneMesh));
    suzanneObj->SetPos(glm::vec3(0.0f, 0.0f, -5.0f));

	my_eng::Engine::getInstance().SetScene(my_scene);
	return true;
}

void Game::update(float deltaTime) {
	my_scene->Update(deltaTime);
}

void Game::Destroy(){

}