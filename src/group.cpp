#include "group.h"

Group::Group() : Shape()
{

}
Group::~Group()
{

}
void Group::add(Shape *shape)
{
	shape->parent = this;
	shapes.push_back(shape);
}
void Group::draw(Shader* shader, Camera* cam)
{
	for(auto i : shapes) i->draw(shader, cam);
}
