#include "teleport.h"

Teleport::Teleport(int radius, int num) : Group::Group()
{
	this->radius = radius;
	portal_frame = new ObjLoader("data/blender/teleport.obj");	//nacte blender model portalu
	portal_gate = new Quad();
	portal_gate->setPosition(0, radius, 0);

	this->add(portal_frame);
	this->add(portal_gate);
	portal_frame->setScale(radius);
	portal_gate->setScale(radius);

	if(num < 2) color = {0.1, 1.0, 1.0};	//svetle modra
	else if(num < 4) color = {1.0, 0.1, 1.0};	//fialova
	else if(num < 6) color = {0.1, 1.0, 0.1};	//svetle zelena
	else if(num < 8) color = {1.0, 1.0, 0.1};//žlutá
	else if(num < 10) color = {0.5, 0.5, 0.5};	//bílá
	else color = {1.0, 0.1, 0.1};	//červená
}
float Teleport::distance(glm::vec3 pos)	//počítá vzorečkem vzdálenost roviny a bodu
{
	float alpha = this->yaw / 180 * M_PI;
	float a = -sin(alpha);
	float b = cos(alpha);
	float c = -a*this->position.x - b*this->position.z;
	return a*pos.x + b*pos.z + c;
}
std::array<OBB, 3> Teleport::getOBB()	//kolizní hitbox portálu (hrany)
{
	std::array<OBB, 3> obb;

	glm::mat4 mat4 = portal_frame->getMatrix();

	obb[0].pos = mat4 * glm::vec4(-0.9, 1, 0, 1);
	obb[1].pos = mat4 * glm::vec4(0, 1.9, 0, 1);
	obb[2].pos = mat4 * glm::vec4(0.9, 1, 0, 1);

	obb[0].size = glm::vec3(0.1 * glm::length(mat4[0]), 1 * glm::length(mat4[1]), 0.1 * glm::length(mat4[2]));
	obb[1].size = glm::vec3(0.8 * glm::length(mat4[0]), 0.1 * glm::length(mat4[1]), 0.1 * glm::length(mat4[2]));
	obb[2].size = glm::vec3(0.1 * glm::length(mat4[0]), 1 * glm::length(mat4[1]), 0.1 * glm::length(mat4[2]));

	glm::mat3 size = glm::mat3(mat4);

	for(int i = 0;i < 3;i++)
	{
		obb[i].axisX = glm::normalize(size * glm::vec3{1, 0, 0});
		obb[i].axisY = glm::normalize(size * glm::vec3{0, 1, 0});
		obb[i].axisZ = glm::normalize(size * glm::vec3{0, 0, 1});
	}
	return obb;
}
