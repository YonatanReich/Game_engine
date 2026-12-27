#pragma once
#include <GL/glew.h>
#include <memory>
#include <string>
#include <unordered_map>
namespace my_eng {
	class Texture {
	public:
		Texture(int width, int height, int numChannels, unsigned char* data);
		~Texture();
		GLuint GetID() const;
		void Init(int width, int height, int numChannels, unsigned char* data);
		static std::shared_ptr<Texture> Load(const std::string& path);
	private:
		GLuint my_textureID = 0;
		int my_height = 0;
		int my_width = 0;
		int my_numOfChannels = 0;
	};

	class TextureManager {
	public:
		std::shared_ptr<Texture> GetOrLoadTexture(const std::string& path);

	private:
		std::unordered_map<std::string, std::shared_ptr<Texture>> my_textures; 
	};
}