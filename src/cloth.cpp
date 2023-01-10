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
	int maxSegments = segments + 1;
	//va = new GLfloat;
	for(int i = 0;i < maxSegments;i++)
		for(int j = 0;j < maxSegments;j++)
		pos[i][j].resize(maxSegments);
	generate();
	write();

	int atributes[] = {3, 3, 2, 3, 3, 3};
	init(va, ia, sizeof(va), sizeof(ia), atributes, sizeof(atributes));
}

void Cloth::generate()
{
	for(int x = 0; x < pos.size(); x++)
	{
		for(int y = 0; y < pos[x].size(); y++)
		{
			pos[x][y] = glm::vec3(x, y, sin(x));
		}
	}
}

void Cloth::write(){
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
}
