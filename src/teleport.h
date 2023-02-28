#ifndef TELEPORT_H
#define TELEPORT_H

#include "objloader.h"
#include "quad.h"
#include "group.h"

#include <array>

class Teleport : public Group
{
public:
	int radius;

	Teleport(int radius);
	ObjLoader* portal_frame;
	Quad* portal_gate;
	Teleport* connectedPortal;
	float distance(glm::vec3 pos);
	std::array<OBB, 3> getOBB();
};

#endif // TELEPORT_H
