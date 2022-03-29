#include "quad.h"

Quad::Quad() : Shape()
{
	GLfloat vertex_array[]
	{
		 -1,  -1,  0,    r, g, b,     0,0,    0, 0, 1,
		  1,  -1,  0,    r, g, b,     1,0,    0, 0, 1,
		  1,   1,  0,    r, g, b,     1,1,    0, 0, 1,
		 -1,   1,  0,    r, g, b,     0,1,    0, 0, 1,
	};

	GLint index_array[]
	{
		0,1,2,   0,2,3,
	};

	int atributes[] = {3, 3, 2, 3};
	init(vertex_array, index_array, sizeof(vertex_array), sizeof(index_array), atributes, sizeof(atributes));
}
