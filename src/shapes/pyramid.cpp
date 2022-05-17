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

	int atributes[] = {3, 3, 2, 3};
	init(vertex_array, index_array, sizeof(vertex_array), sizeof(index_array), atributes, sizeof(atributes));
}
OBP Pyramid::getOBP()
{
	OBP obp;
	glm::mat4 mat4 = getMatrix();
	obp.pos = mat4 * glm::vec4(0, 0, 0, 1);
	glm::mat3 size = glm::mat3(mat4);

	obp.axisX = glm::normalize(size * glm::vec3{1, 0, 0});
	obp.axisY = glm::normalize(size * glm::vec3{0, 1, 0});
	obp.axisZ = glm::normalize(size * glm::vec3{0, 0, 1});

	obp.axisN = glm::normalize(size * glm::vec3{0, 1, 2});
	obp.axisW = glm::normalize(size * glm::vec3{-2, 1, 0});
	obp.axisS = glm::normalize(size * glm::vec3{0, 1, -2});
	obp.axisE = glm::normalize(size * glm::vec3{2, 1, 0});

	obp.size.x = glm::length(size[0]);
	obp.size.y = glm::length(size[1]);
	obp.size.z = glm::length(size[2]);

	return obp;
}
