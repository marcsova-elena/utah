#include "group.h"

Group::Group() : Shape()
{

}
void Group::add(Shape *shape)
{
	shape->parent = this;
	shapes.push_back(shape);
}
void Group::draw(Shader* shader)	//zatim jen s light shaderem a meni jen neco, takze pozor na to!
{
	if(shapes.size())
	{
		shader->changeMat4(model_matrix, "model");
		for(auto i : shapes)
		{
			shader->changeVec3(glm::vec3(i->r, i->g, i->b), "material.diffuse");
			shader->changeVec3(glm::vec3(i->r, i->g, i->b), "material.ambient");
			shader->changeVec3(glm::vec3(i->r, i->g, i->b), "material.specular");
			if(i->parent)
				shader->changeMat4(i->parent->getMatrix() * i->getMatrix(), "model");
			else
				shader->changeMat4(i->getMatrix(), "model");
			//spatne volani draw = todo: najit lepsi reseni
			if(i->isGroup())
			{
				Group* i2 = dynamic_cast<Group*> (i);
				i2->draw(shader);
			}
			else
				i->draw();
		}
	}
}
