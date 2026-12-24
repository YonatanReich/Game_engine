#pragma once
#include <vector>
#include "GL/glew.h"
#include <stdint.h>
namespace my_eng {
	struct VertexElement {
		GLuint index; // Attribute location
		GLuint size; // number of components
		GLuint type; // Type of  data (e.g GL_Float, string etc)
		uint32_t offset; //Byter offset from start of vertex;
		//Fixed locations for vertex data
		static constexpr int posIndex = 0;
		static constexpr int colorIndex = 1;
		static constexpr int UVIndex = 2;
		static constexpr int normalIndex = 3;
	};
	//Struct that holds a list of vertex elements
	struct VertexLayout {
		std::vector<VertexElement> elements;
		uint32_t stride = 0; // Totral size of a single vertex
	};
}