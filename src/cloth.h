#ifndef CLOTH_H
#define CLOTH_H

#include <vector>
#include "shape.h"

class Cloth: public Shape
{
private:
		int segments = 20;
		GLfloat *va;
		GLint *ia;
public:
		Cloth(int segments);
		std::vector<std::vector<glm::vec3>> pos;
		void generate();
		void write();
		OBB getOBB();
};

#endif // CLOTH_H
