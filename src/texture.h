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

#endif // TEXTURE_H
