#ifndef PROJECTILE_H
#define PROJECTILE_H
#include "sphere.h"
#include "box.h"

#include <GL/glew.h>
#include <glm/ext.hpp>

class Projectile
{
public:
	float shot_speed = 75;
	glm::vec3 shot_direct;
	glm::vec3 pos;
	glm::vec3 deltaShot;
	glm::vec3 color = {0.88, 0.094, 0.94};	//pozdeji team barva nebo neco jineho - meni barvu strely + barvu jejiho light source
	glm::vec3 lightColor = color * 100;
	glm::vec3 projectileSize = {1.0, 1.0, 1.0};
	Box /*Sphere*/ *projectile;
	Projectile(glm::vec3 shot_direction, glm::vec3 starting_pos, GLfloat yaw, int superPower);

	bool move(const int world_size, double dt);
	void lightShader(Shader *shader, int n);
};

#endif // PROJECTILE_H
