#ifndef PROJECTILE_H
#define PROJECTILE_H
#include "shape.h"
#include <GL/glew.h>
#include <glm/ext.hpp>

class Projectile
{
private:
	glm::vec3 shot_direct;
	glm::vec3 pos;
	float shot_speed = 150;
public:
	Shape *projectile;
	Projectile(glm::vec3 shot_direction, glm::vec3 starting_pos);
	bool move(const int world_size, double dt);
	bool outOfBoundary(const int world_size);
};

#endif // PROJECTILE_H
