#ifndef GROUP_H
#define GROUP_H

#include "shape.h"
#include "shader.h"
#include <vector>

class Group : public Shape
{
public:
	std::vector<Shape*> shapes;
	glm::mat4 model_matrix;
	virtual bool isGroup() {return true;}

	Group();
	~Group();

	void add(Shape* shape);
	void draw(Shader *shader, Camera *cam);
	virtual void makeDirty();
};

#endif // GROUP_H
