#include<render/RenderQueue.h>
#include"render/Mesh.h"
#include"graphics/GraphicsAPI.h"
#include"graphics/ShaderProgram.h"
#include"render/Material.h"
namespace my_eng {

	void RenderQueue::Submit(const RenderCommand& command) {
		my_commands.push_back(command);
	}
	
	void RenderQueue::Draw(GraphicsAPI& graphicsAPI, const CameraData& camData) {
		for (auto& command : my_commands) {
			graphicsAPI.BindMaterial(command.mat);
			auto shaderProg = command.mat->GetShaderProgram();
			shaderProg->SetUniform("uModel", command.modelMatrix);
			shaderProg->SetUniform("uView", camData.viewMatrix);
			shaderProg->SetUniform("uProj", camData.projMatrix);
			graphicsAPI.BindMesh(command.mesh);
			graphicsAPI.DrawMesh(command.mesh);
		}
		my_commands.clear();
	}
}