#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include "group.h"
#include "box.h"
#include "projectile.h"

class Player
{

private:
	std::list<Projectile*> shots;
public:
	Player();
	~Player();

	Group* tank;
	Group* turret;
	Box* tank_head;
	Box* tank_body;
	Box* tank_barrel;

	glm::vec3 pos;
	float angle = 0;
	float speed = 20;
	float turret_speed = 0.04;	//0.04

	void draw(Shader *shader, Camera *cam);
	void movement(double dt);
	void keyboardInput(int key, int action);
	void mouseInput(GLFWwindow* window, double mx, double dt);
	void mouseClick(GLFWwindow * window, int button, int action, int mods);
	void cameraFollow(Camera* cam);

private:
	bool w, s, a, d;
};

#endif // PLAYER_H
