#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include "stb_image.h"

class Texture
{
private:
	unsigned int texture;
public:
	GLenum pUnit;
	Texture(const char *pathToFile, GLenum pUnit = GL_TEXTURE0, GLint reuse = GL_REPEAT);

	void bind();
};

struct TexturePack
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
