#include "render/Material.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "Engine.h"
#include <nlohmann/json.hpp>
namespace my_eng {

	void Material::SetShaderProgram(const std::shared_ptr<ShaderProgram>&shaderProgram) {
		my_shaderProg = shaderProgram;
	}

	void Material::SetParam(const std::string& name, float val) {
		my_numericParams[name] = val;
	}

	void Material::SetParams(const std::string& name, float v0, float v1) {
		my_numericPairParams[name] = { v0,v1 };
	}


	void Material::Bind() {
		if (!my_shaderProg) {
			return;
		}
		my_shaderProg->Bind();

		for (const auto& param : my_numericParams) {
			my_shaderProg->SetUniform(param.first, param.second);
		}

		for (const auto& pair : my_numericPairParams) {
			my_shaderProg->SetUniform(pair.first, pair.second.first, pair.second.second);
		}

		for (const auto& param : my_textures) {
			my_shaderProg->SetTexture(param.first, param.second.get());
		}

	}

	ShaderProgram* Material::GetShaderProgram() {
		return my_shaderProg.get();
	}

	void Material::setParam(const std::string& name, const std::shared_ptr<Texture> texture) {
		my_textures[name] = texture;
	}

	std::shared_ptr<Material> Material::Load(const std::string& path) {
		auto contents = Engine::getInstance().GetFileSys().LoadAssetFileText(path);
		if (contents.empty()) {
			return nullptr;
		}
		nlohmann::json json = nlohmann::json::parse(contents);
		std::shared_ptr<Material> result;
		if (!json.contains("shader")) {
			return nullptr;
		}
		{
			auto shaderObj = json["shader"];
			std::string vertPath = shaderObj.value("vertex", "");
			std::string fragPath = shaderObj.value("fragment", "");
			auto& fs = Engine::getInstance().GetFileSys();
			auto vertSrc = fs.LoadAssetFileText(vertPath);
			auto fragSrc = fs.LoadAssetFileText(fragPath);
			auto& graphicsAPI = Engine::getInstance().GetGraphicsAPI();
			auto ShaderProgram = graphicsAPI.CreateShaderProgram(vertSrc, fragSrc);
			if (!ShaderProgram) {
				return nullptr;
			}
			result = std::make_shared<Material>();
			result->SetShaderProgram(ShaderProgram);
		}
		if (json.contains("params")) {
			auto paramsObj = json["params"];
			if (paramsObj.contains("float")) {
				for (auto& p : paramsObj["float"]) {
					std::string name = p.value("name", "");
					float val = p.value("value", 0.0f);
					result->SetParam(name, val);
				}
			}
			//2 float args
			if (paramsObj.contains("float2")) {
				for (auto& p : paramsObj["float2"]) {
					std::string name = p.value("name", "");
					float val1 = p.value("value1", 0.0f);
					float val2 = p.value("value2", 0.0f);

					result->SetParams(name, val1,val2);
				}
			} 
			//Textrue args
			if (paramsObj.contains("textures")) {
				for (auto& p : paramsObj["textures"]) {
					std::string name = p.value("name", "");
					std::string path = p.value("path", "");
					auto texture = Texture::Load(path);

					result->setParam(name, texture);
				}
			}
		}
		return result;
	 }


}