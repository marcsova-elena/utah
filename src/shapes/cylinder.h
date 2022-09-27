#ifndef CYLINDER_H
#define CYLINDER_H

#include <GL/glew.h>
#include "shape.h"

class Cylinder: public Shape
{
private:
	GLfloat *vertex_array;
	GLint *index_array;
	int vertexes;
public:
	Cylinder();
};

#endif // CYLINDER_H
