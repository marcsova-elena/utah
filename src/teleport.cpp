#include "teleport.h"

Teleport::Teleport(int radius) : Group::Group()
{
	portal_frame = new ObjLoader("data/teleport.obj");	//nacte blender model portalu
	portal_gate = new Quad();
	portal_gate->setPosition(0, radius, 0);

	this->add(portal_frame);
	this->add(portal_gate);
	portal_frame->setScale(radius);
	portal_gate->setScale(radius);
}
float Teleport::distance(glm::vec3 pos)
{
	float alpha = this->yaw / 180 * M_PI;
	float a = -sin(alpha);
	float b = cos(alpha);
	float c = -a*this->position.x - b*this->position.z;
	return a*pos.x + b*pos.z + c;
}
