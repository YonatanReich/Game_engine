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
	};
	//Struct that holds a list of vertex elements
	struct VertexLayout {
		std::vector<VertexElement> elements;
		uint32_t stride = 0; // Totral size of a single vertex
	};
}