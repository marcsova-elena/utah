#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "texture.h"

class Framebuffer
{
public:
	unsigned int fbo, rbo;
	Texture *texture;

	Framebuffer(int width, int height);


	void resize(unsigned int width, unsigned int height);
	void bind();
	void unbind();
};

#endif // FRAMEBUFFER_H
