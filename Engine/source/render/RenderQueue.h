#pragma once
#include<vector>
#include<glm/mat4x4.hpp>
#include "Common.h"
namespace my_eng {
	class Mesh;
	class Material;
	class GraphicsAPI;
	//Strcut that represents individual draw commands to the gpu
	struct RenderCommand {
		Mesh* mesh = nullptr;
		Material* mat = nullptr;
		glm::mat4 modelMatrix;
	};

	

	class RenderQueue {
	public:
		//Add a render command
		void Submit(const RenderCommand& command);
		//Execute all render commands from the queue
		void Draw(GraphicsAPI& graphicsAPI, const CameraData& camData,const std::vector<LightData> lights);
	private:
		std::vector<RenderCommand> my_commands;

	};
}