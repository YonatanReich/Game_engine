#include "render/Mesh.h"
#include "graphics/GraphicsAPI.h"
#include "Engine.h"

namespace my_eng {

	// Creates an indexed mesh: uploads the vertices and indices to the GPU and
	// records in a VAO how to read them. Draw() will use glDrawElements.
	Mesh::Mesh(const VertexLayout& layout, const std::vector<float>& vertices, const std::vector<uint32_t>& indices) {
		// Keep the layout: it says what each vertex contains (position, color...).
		my_vertexLayout = layout;

		// Get the engine's shared graphics interface, which creates the buffers.
		auto& graphicsAPI = Engine::getInstance().GetGraphicsAPI();
		// Copy the vertices to GPU memory, so they aren't re-sent every frame.
		my_VBO = graphicsAPI.CreateVertexBuffer(vertices);
		// Same for the indices.
		my_EBO = graphicsAPI.CreateIndexBuffer(indices);

		// Create the VAO, which remembers all the setup below.
		glGenVertexArrays(1, &my_VAO);
		// Make it active, so the following calls are recorded into it.
		glBindVertexArray(my_VAO);
		// Select our VBO: glVertexAttribPointer uses whichever VBO is bound.
		glBindBuffer(GL_ARRAY_BUFFER, my_VBO);

		// The VBO is only raw bytes, so describe each attribute in it.
		for (auto& elem : my_vertexLayout.elements) {
			// index:    shader input, layout(location = index)
			// size:     number of components (3 for a vec3)
			// type:     component type, e.g. GL_FLOAT
			// GL_FALSE: don't normalize integer values
			// stride:   bytes from one vertex to the next
			// offset:   bytes from the vertex start to this attribute. OpenGL
			//           takes it as a void* for historical reasons, hence the cast.
			glVertexAttribPointer(elem.index, elem.size, elem.type, GL_FALSE,
				my_vertexLayout.stride, (void*)(uintptr_t)elem.offset);
			// Attributes are off by default, so turn this one on.
			glEnableVertexAttribArray(elem.index);
		}
		// Attach the EBO. The VAO must be bound, because it stores this binding.
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, my_EBO);

		// Stop recording. Must come before unbinding the EBO, or the VAO loses it.
		glBindVertexArray(0);
		// Unbind the buffers so later code can't change them by accident.
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

		// Total bytes / bytes per vertex = number of vertices.
		my_vertexCount = (vertices.size() * sizeof(float)) / my_vertexLayout.stride;
		// Each element is one index, so the count is just the vector's size.
		my_indexCount = indices.size();
	}


	// Creates a mesh without indices: every 3 vertices form a triangle.
	// Draw() will use glDrawArrays.
	Mesh::Mesh(const VertexLayout& layout, const std::vector<float>& vertices) {
		// Keep the layout that describes each vertex.
		my_vertexLayout = layout;
		// Get the shared graphics interface.
		auto& graphicsAPI = Engine::getInstance().GetGraphicsAPI();
		// Copy the vertices to GPU memory. There is no EBO in this version.
		my_VBO = graphicsAPI.CreateVertexBuffer(vertices);

		// Create the VAO and make it active, so it records the setup below.
		glGenVertexArrays(1, &my_VAO);
		glBindVertexArray(my_VAO);
		// Select the VBO that the attributes will read from.
		glBindBuffer(GL_ARRAY_BUFFER, my_VBO);

		// Describe and enable each attribute (parameters explained above).
		for (auto& elem : my_vertexLayout.elements) {
			glVertexAttribPointer(elem.index, elem.size, elem.type, GL_FALSE,
				my_vertexLayout.stride, (void*)(uintptr_t)elem.offset);
			glEnableVertexAttribArray(elem.index);
		}

		// Stop recording, then unbind the VBO. The VAO still remembers it.
		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		// Total bytes / bytes per vertex = number of vertices.
		my_vertexCount = (vertices.size() * sizeof(float)) / my_vertexLayout.stride;
	}



	void Mesh::Bind() {
		glBindVertexArray(my_VAO);
	}

	void Mesh::Draw() {
		if (my_indexCount > 0) {
			glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(my_indexCount), GL_UNSIGNED_INT, 0);
		}
		else {
			glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(my_vertexCount));
		}
	}




	 std::shared_ptr<Mesh> Mesh::CreateBox(const glm::vec3& extents) {
		const glm::vec3 half = extents * 0.5f;
		std::vector<float> vertices = {
			//Front face
			half.x, half.y, half.z, 1.0f, 0.0f, 0.0f,  1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
			-half.x, half.y, half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
			-half.x, -half.y, half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
			half.x, -half.y, half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

			//Top face
			half.x, half.y, -half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
			-half.x, half.y, -half.z, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,0.0f, 1.0f, 0.0f,
			-half.x, half.y, half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,0.0f, 1.0f, 0.0f,
			half.x, half.y, half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,0.0f, 1.0f, 0.0f,

			//Right face
			half.x, half.y, -half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,
			half.x, half.y, half.z, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,1.0f, 0.0f, 0.0f,
			half.x, -half.y, half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,1.0f, 0.0f, 0.0f,
			half.x, -half.y, -half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,1.0f, 0.0f, 0.0f,

			//left face
			-half.x, half.y, half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,-1.0f, 0.0f, 0.0f,
			-half.x, half.y, -half.z, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,-1.0f, 0.0f, 0.0f,
			-half.x, -half.y, -half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,-1.0f, 0.0f, 0.0f,
			-half.x, -half.y, half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,-1.0f, 0.0f, 0.0f,

			//Bottom face
			 half.x, -half.y, half.z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,0.0f, -1.0f, 0.0f,
			-half.x, -half.y, half.z, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,0.0f, -1.0f, 0.0f,
			-half.x, -half.y, -half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,0.0f, -1.0f, 0.0f,
			half.x, -half.y, -half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,0.0f, -1.0f, 0.0f,

			//Back face
			-half.x, half.y, -half.z, 1.0f, 0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f, -1.0f,
			half.x, half.y, -half.z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,0.0f, 0.0f, -1.0f,
			half.x, -half.y, -half.z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,0.0f, 0.0f, -1.0f,
			-half.x, -half.y, -half.z, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,0.0f, 0.0f, -1.0f
		};




		std::vector<unsigned int> indices = {
			//Front face
			0,1,2,
			0,2,3,
			//Top face
			 4,5,6,
			 4,6,7,
			 //Right face
			 8,9,10,
			 8,10,11,
			 //Left face
			 12,13,14,
			 12,14,15,
			 //botoom face
			 16,17,18,
			 16,18,19,
			 //Back face
			 20,21,22,
			 20,22,23

		};

		my_eng::VertexLayout vert_layout;
		//Positions
		vert_layout.elements.push_back({ 0,3,GL_FLOAT,0 });
		//Colors
		vert_layout.elements.push_back({ 1,3,GL_FLOAT,sizeof(float) * 3 });
		//UV
		vert_layout.elements.push_back({ 2,2,GL_FLOAT,sizeof(float) * 6 });
		//normals
		vert_layout.elements.push_back({ 3,3,GL_FLOAT,sizeof(float) * 8 });
		vert_layout.stride = sizeof(float) * 11;
		auto mesh = std::make_shared<my_eng::Mesh>(vert_layout, vertices, indices);

		return mesh;
	}

}
