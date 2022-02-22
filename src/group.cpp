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
	for(auto i : shapes) i->draw(shader);
}
