#pragma once
#include <memory>
#include <unordered_map>
#include <string>
namespace my_eng {
	class ShaderProgram;
	//Our material class, we will use it to define the rendering properties of entities 
	class Material {
	public:
		//Sets the shader that defines our material
		void SetShaderProgram(const std::shared_ptr<ShaderProgram>& shaderProgram);
		void SetParams(const std::string& name, float val);
		void SetParams(const std::string& name, float v0, float v1);
		//Binds the shader and sets the uniforms
		void Bind();
		ShaderProgram* GetShaderProgram();

	private:
		std::shared_ptr<ShaderProgram> my_shaderProg;
		std::unordered_map<std::string, float> my_numericParams;
		std::unordered_map<std::string, std::pair<float, float>> my_numericPairParams;
	};
}