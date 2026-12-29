#include <graphics/GraphicsAPI.h>
#include <graphics/ShaderProgram.h>
#include "render/Material.h"
#include"render/Mesh.h"

#include <iostream>
namespace my_eng {

    std::shared_ptr<ShaderProgram> GraphicsAPI::CreateShaderProgram(const std::string& vertexSource, const std::string& fragmentSource) {

        GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
        const char* vertexShaderCStr = vertexSource.c_str();
        glShaderSource(vertexShader, 1, &vertexShaderCStr, nullptr);
        glCompileShader(vertexShader);

        GLint success;
        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
            std::cerr << "ERROR:VERTEX_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
            return nullptr;
        }

        GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        const char* fragmentShaderSourceCStr = fragmentSource.c_str();
        glShaderSource(fragmentShader, 1, &fragmentShaderSourceCStr, nullptr);
        glCompileShader(fragmentShader);

        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
            std::cerr << "ERROR:FRAGMENT_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
            return nullptr;
        }

        GLuint shaderProgramID = glCreateProgram();
        glAttachShader(shaderProgramID, vertexShader);
        glAttachShader(shaderProgramID, fragmentShader);
        glLinkProgram(shaderProgramID);

        glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetProgramInfoLog(shaderProgramID, 512, nullptr, infoLog);
            std::cerr << "ERROR:SHADER_PROGRAM_LINKING_FAILED: " << infoLog << std::endl;
            return nullptr;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        return std::make_shared<ShaderProgram>(shaderProgramID);
    }

    void GraphicsAPI::BindShaderProgram(ShaderProgram* shaderProg) {
        shaderProg->Bind();
    }

    void GraphicsAPI::BindMaterial(Material* material) {
        if (material) {
            material->Bind();
        }
    }

    // Uploads vertex data to a new GPU buffer (VBO) and returns its ID.
    // vertices: raw floats for all vertices, back to back. The buffer doesn't
    //           know their layout; that is set later with glVertexAttribPointer.
    // The caller owns the buffer and must free it with glDeleteBuffers.
    GLuint GraphicsAPI::CreateVertexBuffer(const std::vector<float>& vertices) {
        GLuint VBO = 0;
        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        // Size is in bytes. GL_STATIC_DRAW: uploaded once, drawn many times.
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        return VBO;
    }

    // Uploads index data to a new GPU buffer (EBO) and returns its ID.
    // indices: which vertices form each triangle, 3 per triangle. They are
    //          32-bit, so draw with GL_UNSIGNED_INT.
    // The caller owns the buffer and must free it with glDeleteBuffers.
    // Call with no VAO bound: the EBO binding is stored in the VAO, so this
    // would replace the bound VAO's EBO and then detach it.
    GLuint GraphicsAPI::CreateIndexBuffer(const std::vector<uint32_t>& indices) {
        GLuint EBO = 0;
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t), indices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

        return EBO;
    }

    void GraphicsAPI::BindMesh(Mesh* mesh) {
        if (mesh) {
            mesh->Bind();
        }
    }
    void GraphicsAPI::DrawMesh(Mesh* mesh) {
        if (mesh) {
            mesh->Draw();
        }
    }

    void GraphicsAPI::SetClearColor(float r, float g, float b, float a) {
        glClearColor(r, g, b, a);
    }
    void  GraphicsAPI::ClearBuffers() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }


    const std::shared_ptr<ShaderProgram>& GraphicsAPI::GetDefaultShaderProgram() {
        if (!my_defaultShaderProg) {
            std::string verteShaderSource = R"(
#version 330 core
    layout (location = 0) in vec3 position;
    layout (location = 1) in vec3 color;
    layout(location = 2) in vec2 uv;
    layout(location = 3) in vec3 normal;

    out vec2 vUV;
    out vec3 vNormal;
    out vec3 vFragPos;

    uniform mat4 uModel;
    uniform mat4 uView;
    uniform mat4 uProj;
       

    void main()
    {
        vUV = uv;
        vFragPos = vec3(uModel * vec4(position, 1.0));
        vNormal  = mat3(transpose(inverse(uModel))) * normal;
        gl_Position = uProj * uView * uModel * vec4(position, 1.0);
    })";

            std::string fragShaderSource = R"(
#version 330 core

struct light{
vec3 color;
vec3 pos;
};



    out vec4 FragColor;
    in vec2 vUV;
    in vec3 vNormal;
    in vec3 vFragPos;

    uniform sampler2D baseColorTexture;
    uniform light uLight;
    uniform vec3 uCameraPos;
    

    void main()
    {
        vec3 norm = normalize(vNormal);
        // Diffuse component
        vec3 lightDir = normalize(uLight.pos - vFragPos);
        float diff = max(dot(norm,lightDir), 0.0);
        vec3 diffuse = diff * uLight.color;

       // specular
       vec3 viewDir = normalize( uCameraPos - vFragPos);
       vec3 reflectDir = reflect(-lightDir,norm);
       float spec = pow(max(dot(viewDir, reflectDir),0.0),32.0);
       float specularStrength = 0.5;
       vec3 specular = specularStrength * spec * uLight.color;
       vec3 result = diffuse + specular;



        vec4 texColor = texture(baseColorTexture, vUV);

        FragColor = texColor * vec4(result, 1.0);
    }
)";
            my_defaultShaderProg = CreateShaderProgram(verteShaderSource, fragShaderSource);
        }
        return my_defaultShaderProg;
    }



  }
