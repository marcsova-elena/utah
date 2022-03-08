#ifndef GROUP_H
#define GROUP_H

#include "shape.h"
#include "shader.h"
#include <list>

class Group : public Shape
{
public:
	Group();
	std::list<Shape*> shapes;

	glm::mat4 model_matrix;

	virtual bool isGroup() {return true;}
	void add(Shape* shape);
	void draw(Shader *shader, Camera *cam, glm::mat4 projection);
};

#endif // GROUP_H
