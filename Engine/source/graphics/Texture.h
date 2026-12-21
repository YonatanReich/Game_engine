#pragma once
#include <GL/glew.h>
namespace my_eng {
	class Texture {
	public:
		Texture(int width, int height, int numChannels, unsigned char* data);
		~Texture();
		GLuint GetID() const;
	private:
		GLuint my_textureID = 0;
		int my_height = 0;
		int my_width = 0;
		int my_numOfChannels = 0;
	};
}