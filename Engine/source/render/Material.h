#pragma once
#include <memory>
#include <unordered_map>
#include <string>
namespace my_eng {
	class ShaderProgram;
	class Texture;
	//Our material class, we will use it to define the rendering properties of entities 
	class Material {
	public:
		//Sets the shader that defines our material
		void SetShaderProgram(const std::shared_ptr<ShaderProgram>& shaderProgram);
		void SetParam(const std::string& name, float val);
		void SetParams(const std::string& name, float v0, float v1);
		void setParam(const std::string& name, const std::shared_ptr<Texture> texture);
		//Binds the shader and sets the uniforms
		void Bind();
		ShaderProgram* GetShaderProgram();

		static std::shared_ptr<Material> Load(const std::string& path);

	private:
		std::shared_ptr<ShaderProgram> my_shaderProg;
		std::unordered_map<std::string, float> my_numericParams;
		std::unordered_map<std::string, std::pair<float, float>> my_numericPairParams;
		std::unordered_map<std::string, std::shared_ptr<Texture>> my_textures;
	};
}