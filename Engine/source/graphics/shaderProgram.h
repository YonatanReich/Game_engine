#pragma once
#include <GL/glew.h>
#include <string>
#include <unordered_map>
#include <glm/mat4x4.hpp>
namespace my_eng {
	class Texture;
	class ShaderProgram {
	public:
		//RAII pattern constrcution, to avoid copying or double deletion of a shader object to avoid crashes
		ShaderProgram() = delete;
		ShaderProgram(const ShaderProgram&) = delete;
		ShaderProgram& operator=(const ShaderProgram&) = delete;
		explicit ShaderProgram(GLuint shaderProgramID);
		~ShaderProgram();

		void Bind();
		GLint GetUniformLocation(const std::string& name);
		void SetUniform(const std::string&, float val);
		void SetUniform(const std::string& name, float v0, float v1);
		void SetUniform(const std::string& name, const glm::mat4& mat);
		void setUniform(const std::string& name, const glm::vec3& val);
		void SetTexture(const std::string& name, Texture* texture);

	private:
		GLuint my_ShaderProgID = 0;
	    std::unordered_map<std::string, GLint> my_uniformLocCache;
		int my_curTextureUnit = 0;
	};
}