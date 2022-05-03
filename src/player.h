#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include "group.h"
#include "box.h"
#include "projectile.h"

enum State{
	GROUND,
	AIR,
	ONBOX
};

class Player
{

private:
	std::list<Projectile*> shots;
	State state = GROUND;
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
	glm::vec3 velocity = {0,0,0};
	float speed = 20;
	float turret_speed = 0.04;	//0.04
	float tank_body_return_speed = 0.01;

	void draw(Shader *shader, Camera *cam);
	void movement(double dt, Camera *followingCam, const int POCETBOXU, Box *box[]);
	void keyboardInput(int key, int action);
	void mouseInput(GLFWwindow* window, double mx, double dt, Camera* followingCam);
	void mouseClick(GLFWwindow * window, int button, int action, int mods);
	void jump(double dt);
	void follow_turret();

private:
	bool w, s, a, d;
};

#endif // PLAYER_H
