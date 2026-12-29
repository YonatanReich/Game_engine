#include "graphics/Texture.h"
#include <Engine.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <iostream>
namespace my_eng {
	Texture::Texture(int width, int height, int numChannels, unsigned char* data) :
		my_width(width), my_height(height), my_numOfChannels(numChannels)
	{
		Init(width, height, numChannels, data);
	}
	Texture::~Texture(){
		if (my_textureID > 0) {
			glDeleteTextures(1, &my_textureID);
		}
		}
	GLuint Texture::GetID() const {
		return my_textureID;
	}

	void Texture::Init(int width, int height, int numChannels, unsigned char* data) {
		glGenTextures(1, &my_textureID);
		glBindTexture(GL_TEXTURE_2D, my_textureID);
		GLenum fmt = numChannels == 4 ? GL_RGBA : numChannels == 3 ? GL_RGB : GL_RED;
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		GLint internalFormat = GL_RGB;
		GLenum format = GL_RGB;

		if (numChannels == 4) {
			internalFormat = GL_RGBA;
			format = GL_RGBA;
		}

		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}
	std::shared_ptr<Texture> Texture::Load(const std::string& path) {
		int W, H, numChannels;
		auto& fs = Engine::getInstance().GetFileSys();
		auto fullPath = fs.GetAssetsFolder() / path;
		if (!std::filesystem::exists(fullPath)) {
			return nullptr;
		}
		std::shared_ptr<Texture> result;
		unsigned char* data = stbi_load(fullPath.string().c_str(), &W, &H, &numChannels, 0);
		if (data) {
			result = std::make_shared<my_eng::Texture>(W, H, numChannels, data);
			std::cout << "Image loaded" << "\n";
			stbi_image_free(data);
		}
		return result;
	}

	std::shared_ptr<Texture> TextureManager::GetOrLoadTexture(const std::string& path) {
		auto it = my_textures.find(path);
		if (it != my_textures.end()) {
			return it->second;
		}
		auto texture = Texture::Load(path);
		my_textures[path] = texture;
		return texture;
	}

}