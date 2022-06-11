#ifndef PROJECTILE_H
#define PROJECTILE_H
#include "shape.h"
#include <GL/glew.h>
#include <glm/ext.hpp>

class Projectile
{
private:
	Shape *projectile;
	glm::vec3 shot_direct;
	glm::vec3 pos;
	float shot_speed = 0.3;
public:
	Projectile(glm::vec3 shot_direction, glm::vec3 starting_pos);
	void draw(Shader* shader, Camera* cam);
	bool move(const int world_size);
	bool outOfBoundary(const int world_size);
};

#endif // PROJECTILE_H
