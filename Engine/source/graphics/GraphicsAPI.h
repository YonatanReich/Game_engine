#pragma once
#include <memory>
#include <string>
#include <GL/glew.h>

namespace my_eng {
	//This class will be used as a centralized interface for rendering operations
	class ShaderProgram;
	class Material;
	class GraphicsAPI {
	public:
		std::shared_ptr<ShaderProgram> CreateShaderProgram(const std::string& vertexSource, const std::string& fragmentSource);
		GLuint CreateVertexBuffer(const std::vector<float>& vertices);
		GLuint CreateIndexBuffer(const std::vector<uint32_t>& indices);

		void BindShaderProgram(ShaderProgram*);
		void BindMaterial(Material* material);
	};
}