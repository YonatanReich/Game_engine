#include "TestObject.h"
#include<GLFW/glfw3.h>
#include<iostream>
TestObject::TestObject() {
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
    auto mesh = std::make_shared<my_eng::Mesh>(vert_layout, vertices, indices);
    auto material = std::make_shared<my_eng::Material>();
    material->SetShaderProgram(shaderProgram);
    AddComponent(new my_eng::MeshComponent(material, mesh));
}

void TestObject::Update(float deltaTime) {
    my_eng::GameObject::Update(deltaTime);
    auto position = GetPos();
    auto& input = my_eng::Engine::getInstance().GetInputManager();
    if (input.IsKeyPressed(GLFW_KEY_A)) {
        position.x -= 0.001f;
    }
    else if (input.IsKeyPressed(GLFW_KEY_D)) {
        position.x += 0.001f;
    }

    if (input.IsKeyPressed(GLFW_KEY_S)) {
       position.y -= 0.001f;
    }
    else if (input.IsKeyPressed(GLFW_KEY_W)) {
        position.y += 0.001f;
    }
    SetPos(position);
    
}
