#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include "stb_image.h"

class Texture
{
public:
	Texture(const char *pathToFile);

	unsigned int texture;

	void bind();
};

#endif // TEXTURE_H
