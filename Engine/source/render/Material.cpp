#include "render/Material.h"
#include "graphics/ShaderProgram.h"
namespace my_eng {

	void Material::SetShaderProgram(const std::shared_ptr<ShaderProgram>&shaderProgram) {
		my_shaderProg = shaderProgram;
	}

	void Material::SetParams(const std::string& name, float val) {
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

	}

	ShaderProgram* Material::GetShaderProgram() {
		return my_shaderProg.get();
	}

}