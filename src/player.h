#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include "group.h"
#include "box.h"
#include "quad.h"
#include "pyramid.h"
#include "projectile.h"

class Player
{

private:
	bool inAir = false;
public:
	Player();
	~Player();

	Group* tank;
	Group* turret;
	Box* tank_head;
	Box* tank_body;
	Box* tank_barrel;

	std::list<Projectile*> shots;

	glm::vec3 pos;
	glm::vec3 velocity = {0,0,0};
	float speed = 4000;		//POZOR, JESTLI CHCES ZMENIT MUSIS ZMENIT I VE FUNKCI MOVEMENT!!!	//2000
	float turret_speed = 0.04;	//0.04
	float tank_body_return_speed = 0.01;

	void draw(Shader *shader, Camera *cam);
	void movement(double dt, Camera *followingCam, const int POCETBOXU, const int POCETPYRAMID, const int POCETPORTALU, Box *box[], Pyramid *pyramid[], Quad* borders[4], Quad *portal_gate[], Group *connectedPortal[]);
	void keyboardInput(int key, int action);
	void mouseInput(GLFWwindow* window, double mx, double dt, Camera* followingCam);
	void mouseClick(GLFWwindow * window, int button, int action, int mods);
	void bulletMovement(double dt, const int world_size);
	void jump(double dt);
	void teleport(Group *connectedPortal[], int num);	//teleportuje se portalem

private:
	bool w, s, a, d, shift;
};

#endif // PLAYER_H
