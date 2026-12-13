#pragma once
#include<vector>
namespace my_eng {
	class Mesh;
	class Material;
	class GraphicsAPI;
	//Strcut that represents individual draw commands to the gpu
	struct RenderCommand {
		Mesh* mesh = nullptr;
		Material* mat = nullptr;
	};

	class RenderQueue {
	public:
		//Add a render command
		void Submit(const RenderCommand& command);
		//Execute all render commands from the queue
		void Draw(GraphicsAPI& graphicsAPI);
	private:
		std::vector<RenderCommand> my_commands;

	};
}