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
	float shot_speed = 0.01;
public:
	Projectile(glm::vec3 shot_direction, glm::vec3 starting_pos);
	bool draw(Shader* shader, Camera* cam);
	void move();
};

#endif // PROJECTILE_H
