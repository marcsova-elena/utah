#include "quad.h"

Quad::Quad() : Shape()
{
	GLfloat vertex_array[]
	{
		 -1,  -1,  0,    r, g, b,     0,0,    0, 0, 1,		1, 0, 0,		0, 1, 1,
		  1,  -1,  0,    r, g, b,     1,0,    0, 0, 1,		1, 0, 0,		0, 1, 1,
		  1,   1,  0,    r, g, b,     1,1,    0, 0, 1,		1, 0, 0,		0, 1, 1,
		 -1,   1,  0,    r, g, b,     0,1,    0, 0, 1,		1, 0, 0,		0, 1, 1,
	};

	GLint index_array[]
	{
		0,1,2,   0,2,3,
	};

	int atributes[] = {3, 3, 2, 3, 3, 3};
	init(vertex_array, index_array, sizeof(vertex_array), sizeof(index_array), atributes, sizeof(atributes));
}

OBB Quad::getOBB(bool border)
{
	OBB obb;
	glm::mat4 mat4 = getMatrix();
	obb.pos = mat4 * glm::vec4(0, 0, 0, 1);
	glm::mat3 size = glm::mat3(mat4);

	obb.axisX = glm::normalize(size * glm::vec3{1, 0, 0});
	obb.axisY = glm::normalize(size * glm::vec3{0, 1, 0});
	obb.axisZ = glm::normalize(size * glm::vec3{0, 0, 1});

	obb.size.x = glm::length(size[0]);
	if(border)	//aby neslo preskocit border
		obb.size.y = 300;
	else
		obb.size.y = glm::length(size[1]);
	obb.size.z = 0;

	return obb;
}
