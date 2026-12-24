#include "render/Mesh.h"
#include "graphics/GraphicsAPI.h"
#include "Engine.h"
#define CGLTF_IMPLEMENTATION
#include <cgltf.h>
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

	std::shared_ptr<Mesh> Mesh::Load(const std::string& path) {
		// The mesh we will build and return (stays null if loading fails)
		std::shared_ptr<Mesh> result;
		// Read the whole glTF/GLB file from the assets folder into memory
		auto contents = Engine::getInstance().GetFileSys().LoadAssetFileText(path);

		// Missing or empty file, nothing to parse
		if (contents.empty()) {
			return nullptr;
		}

		// Helper: reads element i of an accessor as n floats into out.
		// out is zeroed first so components the accessor doesn't have stay 0.
		// Returns true on success (cgltf returns 1 when the read worked).
		auto readFloats = [](const cgltf_accessor* acc, cgltf_size i, float* out, int n) {
			std::fill(out, out + n, 0.0f);
			return cgltf_accessor_read_float(acc, i, out, n) == 1;
			};

		// Helper: reads element i of an index accessor as a single uint.
		// Falls back to index 0 if the read fails.
		auto readIndex = [](const cgltf_accessor* acc, cgltf_size i) {
			cgltf_uint out = 0;
			cgltf_bool ok = cgltf_accessor_read_uint(acc, i, &out, 1);
			return ok ? static_cast<uint32_t>(out) : 0;
			};

		// Parse the file contents into a cgltf_data structure (the node/mesh/accessor description).
		// Default options let cgltf auto-detect glTF (json) vs GLB (binary).
		cgltf_options options = {};
		cgltf_data* data = nullptr;
		cgltf_result res = cgltf_parse(&options, contents.data(), contents.size(), &data);
		if (res != cgltf_result_success) {
			return nullptr;
		}

		// Load the binary buffers (.bin files) the glTF refers to.
		// They are resolved relative to the model's folder, so we strip the file name from the path.
		auto fullPath = Engine::getInstance().GetFileSys().GetAssetsFolder() / path;
		res = cgltf_load_buffers(&options, data, fullPath.remove_filename().string().c_str());
		if (res != cgltf_result_success) {
			// Parsing allocated data, so free it before bailing out
			cgltf_free(data);
			return nullptr;
		}

		// If both steps succeeded, data holds meshes, accessors and buffer views
		std::shared_ptr<Mesh> cgltf_result = nullptr;

		// A glTF file can hold several meshes, each made of one or more primitives (draw calls)
		for (cgltf_size mi = 0; mi < data->meshes_count; ++mi) {
			auto& mesh = data->meshes[mi];
			for (cgltf_size pi = 0; pi < mesh.primitives_count; ++pi) {
				auto& primitive = mesh.primitives[pi];

				// We only support plain triangle lists (no lines, points, strips or fans)
				if (primitive.type != cgltf_primitive_type_triangles) {
					continue;
				}

				// vertLayout describes how the interleaved vertex buffer is organised.
				// accessors[] remembers, per attribute slot, where to read that attribute's data from.
				VertexLayout vertLayout;
				cgltf_accessor* accessors[4] = { nullptr, nullptr, nullptr, nullptr };

				// Go over the attributes of this primitive (position, normal, color, uv, ...)
				for (cgltf_size ai = 0; ai < primitive.attributes_count; ++ai) {
					auto& attr = primitive.attributes[ai];
					auto acc = attr.data;
					if (!acc) {
						continue;
					}

					// Describe this attribute as a vertex element (float based)
					VertexElement elem;
					elem.type = GL_FLOAT;

					switch (attr.type) {
					case cgltf_attribute_type_position: {
						accessors[VertexElement::posIndex] = acc;
						elem.index = VertexElement::posIndex;
						elem.size = 3;
					}break;
					case cgltf_attribute_type_color: {
						// Only the first color set is used
						if (attr.index != 0) {
							continue;
						}
						accessors[VertexElement::colorIndex] = acc;
						elem.index = VertexElement::colorIndex;
						elem.size = 3;
					}break;
					case cgltf_attribute_type_texcoord: {
						// Only the first uv set is used
						if (attr.index != 0) {
							continue;
						}
						accessors[VertexElement::UVIndex] = acc;
						elem.index = VertexElement::UVIndex;
						elem.size = 3;
					}break;
					case cgltf_attribute_type_normal: {
						
						accessors[VertexElement::normalIndex] = acc;
						elem.index = VertexElement::normalIndex;
						elem.size = 3;
					}break;
					default:
						// Attributes we don't use (normals, tangents, ...) are skipped
						continue;
					}

					// Place the element after the previous ones in the vertex and grow the stride
					if (elem.size > 0) {
						elem.offset = vertLayout.stride;
						vertLayout.stride += elem.size * sizeof(float);
						vertLayout.elements.push_back(elem);
					}
				}

				// Nothing to draw without positions
				if (!accessors[VertexElement::posIndex]) {
					continue;
				}
				// Number of vertices in this primitive, taken from the position accessor
				auto vertCount = accessors[VertexElement::posIndex]->count;
				std::vector<float> vertices;
				//Resize the vertices array to have enough space to hold all vertices. the math is the size of 1 vertex divided by the size of float, this is one 
				//element, than we multiply that by how many elements we need
				vertices.resize((vertLayout.stride / sizeof(float)) * vertCount);

				// Fill the interleaved vertex buffer: for every vertex, copy each attribute into its slot
				for (cgltf_size vi = 0; vi < vertCount; ++vi) {
					for (auto& el : vertLayout.elements) {
						// Skip attributes this primitive has no data for
						if (!accessors[el.index]) {
							continue;
						}
						// Position in the float array: start of this vertex (vi * stride) plus the attribute's
						// byte offset inside the vertex, converted from bytes to floats
						auto idx = (vi * vertLayout.stride + el.offset) / sizeof(float);
						// Where cgltf should write this attribute's floats
						float* outData = &vertices[idx];
						readFloats(accessors[el.index], vi, outData, el.size);
					}

				}
				// Indexed primitive: read every index into a list and build an indexed mesh
				if (primitive.indices) {
					auto indexCount = primitive.indices->count;
					std::vector<uint32_t> indices(indexCount);
					for (cgltf_size i = 0; i < indexCount; ++i) {
						indices[i] = readIndex(primitive.indices, i);
					}
					result = std::make_shared<Mesh>(vertLayout, vertices, indices);
				}
				// Non-indexed primitive: vertices are drawn in order
				else {
					result = std::make_shared<Mesh>(vertLayout, vertices);
				}
				// We only return one mesh, so stop at the first primitive that built successfully
				if (result) {
					break;
				}
			}

			// Same early exit for the outer mesh loop
			if (result) {
				break;
			}

		}
		// The data is copied into the GPU buffers by the Mesh constructor, so the parsed glTF can be freed
		cgltf_free(data);
		return result;
	}

	 std::shared_ptr<Mesh> Mesh::Createcube() {
		std::vector<float> vertices = {
			//Front face
			0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,  1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
			-0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
			-0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
			0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

			//Top face
			0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
			-0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,0.0f, 1.0f, 0.0f,
			-0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,0.0f, 1.0f, 0.0f,
			0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,0.0f, 1.0f, 0.0f,

			//Right face
			0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,
			0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,1.0f, 0.0f, 0.0f,
			0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,1.0f, 0.0f, 0.0f,
			0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,1.0f, 0.0f, 0.0f,

			//left face
			-0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,-1.0f, 0.0f, 0.0f,
			-0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,-1.0f, 0.0f, 0.0f,
			-0.5f, -0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,-1.0f, 0.0f, 0.0f,
			-0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,-1.0f, 0.0f, 0.0f,

			//Bottom face
			 0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,0.0f, -1.0f, 0.0f,
			-0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f ,1.0f,0.0f, -1.0f, 0.0f,
			-0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,0.0f, -1.0f, 0.0f,
			0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,0.0f, -1.0f, 0.0f,

			//Back face
			-0.5f, 0.5f,-0.5f, 1.0f, 0.0f, 0.0f,  1.0f, 1.0f,  0.0f, 0.0f, -1.0f,
			0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,0.0f, 0.0f, -1.0f,
			0.5f, -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,0.0f, 0.0f, -1.0f,
			-0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,0.0f, 0.0f, -1.0f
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