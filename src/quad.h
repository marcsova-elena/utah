#ifndef QUAD_H
#define QUAD_H
#include <GL/glew.h>
#include "shape.h"

class Quad : public Shape
{
private:
	GLfloat width,lenght;

public:
	Quad();

};

#endif  //QUAD_H
