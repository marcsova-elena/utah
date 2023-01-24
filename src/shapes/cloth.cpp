#include "cloth.h"

#define POS(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define COL(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define UV(x, y) va[n++] = x; va[n++] = y;
#define NORM(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define TAN(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define BITAN(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;

Cloth::Cloth(int segments) : Shape()
{
	this->segments = segments;
	int points = segments + 1;
	GLfloat va[points * points * 17];
	GLint ia[segments * segments * 6];

	pos.resize(points);
	for(int i = 0;i < points;i++)
			pos[i].resize(points);
	generate();
	write(va, ia);

	int atributes[] = {3, 3, 2, 3, 3, 3};
	init(va, ia, sizeof(va), sizeof(ia), atributes, sizeof(atributes));
}

void Cloth::generate()
{
	float shift = 2.0 / segments;
	float xx = -1;
	for(int x = 0; x < pos.size(); x++)
	{
		float yy = -1;
		for(int y = 0; y < pos[x].size(); y++)
		{
			pos[x][y] = glm::vec3(xx, yy, 0);	//sin(xx*3.14)
			yy += shift;
		}
		xx += shift;
	}
}

void Cloth::write(GLfloat va[], GLint ia[])
{
	int n = 0;
	//va
	for(int x = 0; x < pos.size(); x++)
	{
		for(int y = 0; y < pos[x].size(); y++)
		{
			POS(pos[x][y].x,pos[x][y].y,pos[x][y].z);
			COL(r, g, b);
			UV(x, y);
			NORM(0, 1, 0);
			TAN(0, 0, 1);
			BITAN(1, 0, 0);
		}
	}
	n = 0;
	int points = segments + 1;
	for(int j = 0;j < segments;j++)
		for(int i = 0;i < segments;i++)
		{
			ia[n++] = i + points * j;
			ia[n++] = i + 1 + points * j;
			ia[n++] = i + points * (j+1);

			ia[n++] = i + 1 + points * j;
			ia[n++] = i + points * (j+1);
			ia[n++] = i + 1 + points * (j+1);
		}
}
