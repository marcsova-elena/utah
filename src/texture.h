#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include "stb_image.h"

class BaseTexture{
public:
	GLenum pUnit;
	virtual void bind(){
	}

};

class Texture: public BaseTexture
{
private:
public:
	unsigned int texture;
	GLenum pUnit;
	GLenum format;

	Texture(const char *pathToFile, GLenum pUnit = GL_TEXTURE0, GLint reuse = GL_REPEAT);
	Texture(int texWidth, int texHeight, GLenum pUnit = GL_TEXTURE0, GLenum format = GL_RGB);

	void bind();
	void resize(int texWidth, int texHeight);

};

struct TexturePack: public BaseTexture
{
	Texture* base_color_texture;
	Texture* metal_texture;
	Texture* normal_texture;

	TexturePack(const char* base_color_path, const char* metal_path, const char* normal_path)
	{
		base_color_texture = new Texture(base_color_path);
		metal_texture = new Texture(metal_path, GL_TEXTURE1);
		normal_texture = new Texture(normal_path, GL_TEXTURE2);
	}
};

#endif // TEXTURE_H
