#include "graphics/Texture.h"

namespace my_eng {
	Texture::Texture(int width, int height, int numChannels, unsigned char* data) :
		my_width(width), my_height(height), my_numOfChannels(numChannels)
	{
		glGenTextures(1, &my_textureID);
		glBindTexture(GL_TEXTURE_2D, my_textureID);
		GLenum fmt = numChannels == 4 ? GL_RGBA : numChannels == 3 ? GL_RGB : GL_RED;
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexImage2D(GL_TEXTURE_2D, 0, fmt, width, height, 0, fmt, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


	}
	Texture::~Texture(){
		if (my_textureID > 0) {
			glDeleteTextures(1, &my_textureID);
		}
		}
	GLuint Texture::GetID() const {
		return my_textureID;
	}
}