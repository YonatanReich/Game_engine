#include<render/RenderQueue.h>
#include"render/Mesh.h"
#include"graphics/GraphicsAPI.h"
namespace my_eng {

	void RenderQueue::Submit(const RenderCommand& command) {
		my_commands.push_back(command);
	}
	
	void RenderQueue::Draw(GraphicsAPI& graphicsAPI) {
		for (auto& command : my_commands) {
			graphicsAPI.BindMaterial(command.mat);
			graphicsAPI.BindMesh(command.mesh);
			graphicsAPI.DrawMesh(command.mesh);
		}
		my_commands.clear();
	}
}