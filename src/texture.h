#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"

class Texture
{
public:
	Texture(const char *pathToFile);
	void bind();
	unsigned int texture;
};

#endif // TEXTURE_H
