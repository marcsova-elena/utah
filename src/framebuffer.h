#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "texture.h"
#include "cubemap.h"

class Framebuffer
{
public:
	unsigned int fbo, rbo;
	Texture *textures[10];
	int num_textures;

	Framebuffer(int width, int height, GLenum format = GL_RGB, int num_textures = 1, GLenum unit = GL_TEXTURE0, bool depthAndStencil = true);
	~Framebuffer();

	void resize(unsigned int width, unsigned int height);
	void attach(Cubemap* cubemap, int side, int mipLevels);
	void bind();
	void unbind();
	void clear();
};

#endif // FRAMEBUFFER_H
