#ifndef CUBEMAP_H
#define CUBEMAP_H

#include <GL/glew.h>
#include "stb_image.h"

class Cubemap
{
public:
	unsigned int texture;

	Cubemap(const char *pathToFile);

	void bind();
};

#endif // CUBEMAP_H
