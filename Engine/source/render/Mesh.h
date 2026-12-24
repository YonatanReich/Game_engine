#pragma once
#include <GL/glew.h>
#include "graphics/VertexLayout.h"
#include <memory>
#include <string>
#include <vector>
namespace my_eng {
	//A container for 3D geometry data
	class Mesh {

	public:
		Mesh(const Mesh&) = delete;
		Mesh& operator=(const Mesh&) = delete;
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices, const std::vector<uint32_t>& indices);
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices);

		static std::shared_ptr<Mesh> Createcube();
		static std::shared_ptr<Mesh> Load(const std::string& path);


		void Bind();
		void Draw();

	private:
		VertexLayout my_vertexLayout;
		size_t my_vertexCount = 0;
		size_t my_indexCount = 0;
		GLuint my_VBO = 0;
		GLuint my_EBO = 0;
		GLuint my_VAO = 0;
	};
}