#include "cloth.h"

#define POS(x, y, z) va[n++] = x; va[n++] = x; va[n++] = x;
#define COL(x, y, z) va[n++] = x; va[n++] = x; va[n++] = x;
#define UV(x, y) va[n++] = x; va[n++] = y;
#define NORM(x, y, z) va[n++] = x; va[n++] = x; va[n++] = x;
#define TAN(x, y, z) va[n++] = x; va[n++] = x; va[n++] = x;
#define BITAN(x, y, z) va[n++] = x; va[n++] = x; va[n++] = x;

Cloth::Cloth(int segments) : Shape()
{
	this->segments = segments;
	va = new int[segments * segments * 17];
	ia = new int[]


	pos.resize(segments);
	generate();
	write();

	int atributes[] = {3, 3, 2, 3, 3, 3};
	init(va, ia, sizeof(va), sizeof(ia), atributes, sizeof(atributes));
}

void Cloth::generate(){
	for(int x = 0; x < pos.size(); x++){
		for(int y = 0; y < pos[x].size(); y++){
			pos[x][y][0] = x;
			pos[x][y][1] = y;
			pos[x][y][2] = sin(x);
		}
	}
}

void Cloth::write(){
	for(int x = 0; x < pos.size(); x++){
		for(int y = 0; y < pos[x].size(); y++){
			POS(pos[x][y][0],pos[x][y][1],pos[x][y][2]);
			COL(r, g, b);
			UV(x, y);
			NORM(0, 1, 0);
			TAN(0, 0, 1);
			BITAN(1, 0, 0);
		}
	}
}
