#include "pyramid.h"

Pyramid::Pyramid() : Shape::Shape()
{
		GLfloat vertex_array[] =
		{
				// position	   color			UV          normál

				//Back triangle - vrcholy 1 2 3
				-1, -1, -1,	   r, g, b,	       0, 0,		-1, 1, 0,
				-1, -1,  1,	   r, g, b,	       1, 0,		-1, 1, 0,
				0,  1,  0,	   r, g, b,	       0.5, 0.5,	-1, 1, 0,

				//Front triangle - vrcholy 5 4 3
				1, -1,  1,	   r, g, b,	       1, 1,		1, 1, 0,
				1, -1, -1,	   r, g, b,	       0, 1,		1, 1, 0,
				0,  1,  0,	   r, g, b,	       0.5, 0.5,	1, 1, 0,

				//Right triangle - vrcholy 4 1 3
				1, -1, -1,	   r, g, b,	       0, 1,		0, 1, -1,
				-1, -1, -1,	   r, g, b,	       0, 0,		0, 1, -1,
				0,  1,  0,	   r, g, b,	       0.5, 0.5,	0, 1, -1,

				//Left triangle - vrcholy 2 5 3
				-1, -1,  1,	   r, g, b,	       1, 0,		0, 1,  1,
				1, -1,  1,	   r, g, b,	       1, 1,		0, 1,  1,
				0,  1,  0,	   r, g, b,	       0.5, 0.5,	0, 1,  1,
		};

		GLint index_array[] =
		{
				//Back triangle
				0, 1, 2,

				//Front triangle
				3, 4, 5,

				//Right triangle
				6, 7, 8,

				//Left triangle
				9, 10, 11,
		};

		values atributes[] =
		{
			{3, 0},
			{3, 3},
			{2, 6},
			{3, 8}
		};
		init(vertex_array, index_array, sizeof(vertex_array), sizeof(index_array), atributes);
}
