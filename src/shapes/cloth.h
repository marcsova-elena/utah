#ifndef CLOTH_H
#define CLOTH_H

#include <vector>
#include "shape.h"

class Cloth: public Shape
{
private:
		int segments = 20;
public:
		Cloth(int segments);
		std::vector<std::vector<glm::vec3>> pos;
		void generate();
		void write(GLfloat va[], GLint ia[]);
		OBB getOBB();
};

#endif // CLOTH_H
