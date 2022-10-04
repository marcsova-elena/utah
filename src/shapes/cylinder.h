#ifndef CYLINDER_H
#define CYLINDER_H

#include <GL/glew.h>
#include "shape.h"

class Cylinder: public Shape
{
private:
	int vertexes;
public:
	Cylinder(int width = 10, int height = 2);
	void generate(int height,int width);
};

#endif // CYLINDER_H
