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
	glm::vec3 dir;
	float speed = 20;
	float turret_speed = 0.04;	//0.04

	void draw(Shader *shader, Camera *cam);
	void movement(double dt, Camera *followingCam);
	void keyboardInput(int key, int action);
	void mouseInput(GLFWwindow* window, double mx, double dt, Camera* followingCam);
	void mouseClick(GLFWwindow * window, int button, int action, int mods);

private:
	bool w, s, a, d;
};

#endif // PLAYER_H
