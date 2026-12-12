#include "render/Material.h"
#include "graphics/ShaderProgram.h"
namespace my_eng {

	void Material::SetShaderProgram(const std::shared_ptr<ShaderProgram>&shaderProgram) {
		my_shaderProg = shaderProgram;
	}

	void Material::SetParams(const std::string& name, float val) {
		my_numericParams[name] = val;
	}

	void Material::Bind() {
		if (!my_shaderProg) {
			return;
		}
		my_shaderProg->Bind();

		for (const auto& param : my_numericParams) {
			my_shaderProg->SetUniform(param.first, param.second);
		}
	}


}