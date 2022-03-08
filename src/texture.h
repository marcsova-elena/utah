#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include "stb_image.h"

class Texture
{
public:
	unsigned int texture;

	Texture(const char *pathToFile);

	void bind();

};

#endif // TEXTURE_H
