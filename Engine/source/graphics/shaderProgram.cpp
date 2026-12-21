#include "graphics/ShaderProgram.h"
#include<glm/gtc/type_ptr.hpp>
#include <graphics/Texture.h>
namespace my_eng {

	ShaderProgram::ShaderProgram(GLuint shaderProgramID) : my_ShaderProgID(shaderProgramID) {}

    ShaderProgram::~ShaderProgram() {
	   glDeleteProgram(my_ShaderProgID);
   }

	void ShaderProgram::Bind() {
		glUseProgram(my_ShaderProgID);
		my_curTextureUnit = 0;
	}

	GLint ShaderProgram::GetUniformLocation(const std::string& name) {
		//Check if the uniform is in our cache, if not, insert it
		auto it = my_uniformLocCache.find(name);
		if (it != my_uniformLocCache.end()) {
			return it->second;
		}
		GLint location = glGetUniformLocation(my_ShaderProgID, name.c_str());
		my_uniformLocCache[name] = location;
		return location;
	}

	void ShaderProgram::SetUniform(const std::string& name, float val) {
		auto loc = GetUniformLocation(name);
		glUniform1f(loc, val);
	}

	void ShaderProgram::SetUniform(const std::string& name, float v0, float v1) {
		auto loc = GetUniformLocation(name);
		glUniform2f(loc, v0, v1);
	}
	// send a 4x4 matrix to a mat4 uniform in our shader
	void ShaderProgram::SetUniform(const std::string& name, const glm::mat4& mat) {
		auto loc = GetUniformLocation(name);
		glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(mat));
	}

	void ShaderProgram::SetTexture(const std::string& name, Texture* texture) {
		auto loc = GetUniformLocation(name);
		glActiveTexture(GL_TEXTURE0 + my_curTextureUnit);
		glBindTexture(GL_TEXTURE_2D, texture->GetID());
		glUniform1i(loc, my_curTextureUnit);
		++my_curTextureUnit;
	}


}