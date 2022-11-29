#include "box.h"

Box::Box() : Shape() //zadej původní lokaci a barvu
{
	//vao veci
	GLfloat vertex_array[] =
	{
		//top
		-1, 1, -1,	   r, g, b,    0, 0,		0, 1, 0,	 0, 0, 1,		1, 0, 0,
		 1, 1, -1,	   r, g, b,    0, 1,		0, 1, 0,	 0, 0, 1,		1, 0, 0,
		 1, 1,  1,	   r, g, b,    1, 1,		0, 1, 0,	 0, 0, 1,		1, 0, 0,
		-1, 1,  1,	   r, g, b,    1, 0,		0, 1, 0,	 0, 0, 1,		1, 0, 0,


		//Buttom face
		-1, -1,-1,	   r, g, b,    0, 0,		0, -1, 0,	 0, 0, 1,		1, 0, 0,
		 1, -1,-1,	   r, g, b,    0, 1,		0, -1, 0,	 0, 0, 1,		1, 0, 0,
		 1, -1, 1,	   r, g, b,    1, 1,		0, -1, 0,	 0, 0, 1,		1, 0, 0,
		-1, -1, 1,	   r, g, b,    1, 0,		0, -1, 0,	 0, 0, 1,		1, 0, 0,

		//Front face
		-1, -1, 1,	   r, g, b,    0, 0,		0, 0, 1,	1, 0, 0,		0, 1, 0,
		1, -1, 1,	   r, g, b,    1, 0,		0, 0, 1,	1, 0, 0,		0, 1, 0,
		 1,  1, 1,	   r, g, b,    1, 1,		0, 0, 1,	1, 0, 0,		0, 1, 0,
		-1,  1, 1,	   r, g, b,    0, 1,		0, 0, 1,	1, 0, 0,		0, 1, 0,

		//Back face
		-1, -1, -1,	  r, g, b,     0, 0,		0, 0, -1,	1, 0, 0,		0, 1, 0,
		 1, -1, -1,	  r, g, b,     1, 0,		0, 0, -1,	1, 0, 0,		0, 1, 0,
		 1,  1, -1,	  r, g, b,     1, 1,		0, 0, -1,	1, 0, 0,		0, 1, 0,
		-1,  1, -1,	  r, g, b,     0, 1,		0, 0, -1,	1, 0, 0,		0, 1, 0,

		//Left face
		 1, -1, -1,	  r, g, b,     0, 0,		1, 0, 0,	0, 0, 1,	0, 1, 0,
		 1,  1, -1,	  r, g, b,     0, 1,		1, 0, 0,	0, 0, 1,	0, 1, 0,
		 1,  1,  1,	  r, g, b,     1, 1,		1, 0, 0,	0, 0, 1,	0, 1, 0,
		 1, -1,  1,	  r, g, b,     1, 0,		1, 0, 0,	0, 0, 1,	0, 1, 0,

		//Right face
		-1, -1, -1,	  r, g, b,     0, 0,		-1, 0, 0,	0, 0, 1,	0, 1, 0,
		-1,  1, -1,	  r, g, b,     0, 1,		-1, 0, 0,	0, 0, 1,	0, 1, 0,
		-1,  1,  1,	  r, g, b,     1, 1,		-1, 0, 0,	0, 0, 1,	0, 1, 0,
		-1, -1,  1,	  r, g, b,     1, 0,		-1, 0, 0,	0, 0, 1,	0, 1, 0,
	};

	GLint index_array[] =
	{
		//Top face
		0, 1, 2,  0, 2, 3,

		//Buttom face
		4, 5, 6,  4, 6, 7,

		//Front face
		8, 9, 10,  8, 10, 11,

		//Back face
		12, 13, 14,  12, 14, 15,

		//Left face
		16, 17, 18,  16, 18, 19,

		//Right face
		20, 21, 22,  20, 22, 23,
	};
	//todo : zhezcit, da se to udelat lip, ale jsem lina
	int atributes[] = {3, 3, 2, 3, 3, 3};
	init(vertex_array, index_array, sizeof(vertex_array), sizeof(index_array), atributes, sizeof(atributes));
}
OBB Box::getOBB()	//ziskani informaci k naslednemu vypocitani kolize
{
	OBB obb;
	glm::mat4 mat4 = getMatrix();
	obb.pos = mat4 * glm::vec4(0, 0, 0, 1);
	glm::mat3 size = glm::mat3(mat4);

	obb.axisX = glm::normalize(size * glm::vec3{1, 0, 0});
	obb.axisY = glm::normalize(size * glm::vec3{0, 1, 0});
	obb.axisZ = glm::normalize(size * glm::vec3{0, 0, 1});

	obb.size.x = glm::length(size[0]);
	obb.size.y = glm::length(size[1]);
	obb.size.z = glm::length(size[2]);

	return obb;
}
