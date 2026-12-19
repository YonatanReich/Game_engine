#pragma once
#include<vector>
#include<glm/mat4x4.hpp>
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

	struct CameraData {
		glm::mat4 viewMatrix;
		glm::mat4 projMatrix;
	};

	class RenderQueue {
	public:
		//Add a render command
		void Submit(const RenderCommand& command);
		//Execute all render commands from the queue
		void Draw(GraphicsAPI& graphicsAPI, const CameraData& camData);
	private:
		std::vector<RenderCommand> my_commands;

	};
}