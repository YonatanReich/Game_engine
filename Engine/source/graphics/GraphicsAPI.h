#pragma once
#include <memory>
#include <string>
#include <GL/glew.h>
#include<vector>

namespace my_eng {
	//This class will be used as a centralized interface for rendering operations
	class ShaderProgram;
	class Material;
	class Mesh;
	class GraphicsAPI {
	public:
		bool GraphicsAPI::Init() {
			glEnable(GL_DEPTH_TEST);
			return true;
		}
		std::shared_ptr<ShaderProgram> CreateShaderProgram(const std::string& vertexSource, const std::string& fragmentSource);
		const std::shared_ptr<ShaderProgram>& GetDefaultShaderProgram();
		GLuint CreateVertexBuffer(const std::vector<float>& vertices);
		GLuint CreateIndexBuffer(const std::vector<uint32_t>& indices);
		void SetClearColor(float r, float g, float b, float a);
		void ClearBuffers();
		void BindShaderProgram(ShaderProgram*);
		void BindMaterial(Material* material);
		void BindMesh(Mesh* mesh);
		void DrawMesh(Mesh* mesh);

	private:
		std::shared_ptr<ShaderProgram> my_defaultShaderProg;

	};
}