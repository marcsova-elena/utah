#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "texture.h"

class Framebuffer
{
public:
	unsigned int fbo, rbo;
	Texture *textures[10];
	int num_textures;

	Framebuffer(int width, int height, GLenum format = GL_RGB, int num_textures = 1);


	void resize(unsigned int width, unsigned int height);
	void bind(int num_attachments = 0);
	void unbind();
};

#endif // FRAMEBUFFER_H
