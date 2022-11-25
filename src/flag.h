#ifndef FLAG_H
#define FLAG_H

#include "cylinder.h"
#include "quad.h"
#include "group.h"
#include "sphere.h"
#include "box.h"

class Flag : public Group
{
public:
	Flag();
	Cylinder* flag_pole;
	Quad* flag_cloth;
	Sphere* flag_sphere;
	glm::vec3 pos;

	Box* hitbox;
};

#endif // FLAG_H
