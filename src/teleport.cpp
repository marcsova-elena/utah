#include "teleport.h"

Teleport::Teleport(int radius) : Group::Group()
{
	portal_frame = new ObjLoader("data/teleport.obj");	//nacte blender model portalu
	portal_gate = new Quad();
	portal_gate->setPosition(0, radius, 0);

	portal_frame->setScale(radius);
	portal_gate->setScale(radius);
}
