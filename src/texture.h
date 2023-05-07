#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include "stb_image.h"

class Texture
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

struct TexturePack
{
	Texture* albedo;
	Texture* normal;
	Texture* metallic;
	Texture* roughness;
	Texture* ao;
	Texture* opacity;
	Texture* depth;

	TexturePack(const char* albedo_path, const char* normal_path,
				const char* metallic_path, const char* roughness_path,
				const char* ao_path, const char* opacity_path, const char* depth_path)
	{
		albedo = new Texture(albedo_path);
		normal = new Texture(normal_path, GL_TEXTURE1);
		metallic = new Texture(metallic_path, GL_TEXTURE2);
		roughness = new Texture(roughness_path, GL_TEXTURE3);
		ao = new Texture(ao_path, GL_TEXTURE4);
		opacity = new Texture(opacity_path, GL_TEXTURE5);
		depth = new Texture(depth_path, GL_TEXTURE6);
	}
};

#endif // TEXTURE_H
