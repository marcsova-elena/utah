#ifndef BOX_H
#define BOX_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include "shape.h"


class Box : public Shape
{
public:

	Box();
	OBB getOBB();
};

#endif // BOX_H
