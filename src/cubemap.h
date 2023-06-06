#ifndef CUBEMAP_H
#define CUBEMAP_H

#include <GL/glew.h>
#include "stb_image.h"

class Cubemap
{
public:
	unsigned int texture;
	GLenum pUnit;

	Cubemap(const char *pathToFile, GLenum pUnit = GL_TEXTURE0);
	Cubemap(unsigned int size, GLenum unit = GL_TEXTURE0, GLenum min_filter = GL_LINEAR_MIPMAP_LINEAR);

	void bind();
};

#endif // CUBEMAP_H
