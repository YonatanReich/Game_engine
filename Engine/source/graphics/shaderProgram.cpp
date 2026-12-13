#include "graphics/ShaderProgram.h"

namespace my_eng {

	ShaderProgram::ShaderProgram(GLuint shaderProgramID) : my_ShaderProgID(shaderProgramID) {}

    ShaderProgram::~ShaderProgram() {
	   glDeleteProgram(my_ShaderProgID);
   }

	void ShaderProgram::Bind() {
		glUseProgram(my_ShaderProgID);
	}

	GLint ShaderProgram::GetUniformLocation(const std::string& name) {
		//Check if the uniform is in our cache, if not, insert it
		auto it = my_uniformLocCache.find(name);
		if (it != my_uniformLocCache.end()) {
			return it->second;
		}
		GLint location = glGetUniformLocation(my_ShaderProgID, name.c_str());
		my_uniformLocCache[name] = location;
	}

	void ShaderProgram::SetUniform(const std::string& name, float val) {
		auto loc = GetUniformLocation(name);
		glUniform1f(loc, val);
	}

	void ShaderProgram::SetUniform(const std::string& name, float v0, float v1) {
		auto loc = GetUniformLocation(name);
		glUniform2f(loc, v0, v1);
	}
}