#ifndef CUBEMAP_H
#define CUBEMAP_H

#include <GL/glew.h>
#include "stb_image.h"
#include "texture.h"

class Cubemap: public BaseTexture
{
public:
	unsigned int texture;
	GLenum pUnit;
	Cubemap(const char *pathToFile, GLenum pUnit = GL_TEXTURE0);

	void bind();
};

#endif // CUBEMAP_H
