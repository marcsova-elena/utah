#include "group.h"

Group::Group() : Shape()
{

}
Group::~Group()
{
	for(auto i : shapes) delete i;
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
void Group::makeDirty()
{
	Shape::makeDirty();
	for(auto i : shapes) i->makeDirty();
}
