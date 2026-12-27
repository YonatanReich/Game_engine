#include<render/RenderQueue.h>
#include"render/Mesh.h"
#include"graphics/GraphicsAPI.h"
#include"graphics/ShaderProgram.h"
#include"render/Material.h"
namespace my_eng {

	void RenderQueue::Submit(const RenderCommand& command) {
		my_commands.push_back(command);
	}
	
	void RenderQueue::Draw(GraphicsAPI& graphicsAPI, const CameraData& camData, const std::vector<LightData> lights) {
		for (auto& command : my_commands) {
			graphicsAPI.BindMaterial(command.mat);
			auto shaderProg = command.mat->GetShaderProgram();
			shaderProg->SetUniform("uModel", command.modelMatrix);
			shaderProg->SetUniform("uView", camData.viewMatrix);
			shaderProg->SetUniform("uProj", camData.projMatrix);
			shaderProg->setUniform("uCameraPos", camData.pos);

			if (!lights.empty()) {
				auto& light = lights[0];
				shaderProg->setUniform("uLight.color", light.color);
				shaderProg->setUniform("uLight.pos", light.pos);

			}
			graphicsAPI.BindMesh(command.mesh);
			graphicsAPI.DrawMesh(command.mesh);
		}
		my_commands.clear();
	}
}