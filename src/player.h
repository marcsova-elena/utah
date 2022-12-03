#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include "group.h"
#include "box.h"
#include "quad.h"
#include "pyramid.h"
#include "projectile.h"
#include "teleport.h"
#include "objloader.h"
#include "flag.h"

class Player
{

private:
	bool inAir = false;
	double deltaTurret = 0;
	int bottom = 0;
	double camera_angle = -15;
	bool camera_move = true;
public:
	double camera_limit = -0.5;
	Player();
	~Player();

	Group* tank;
	Group* turret;
	ObjLoader* tank_head;
	ObjLoader* tank_body;
	Box* tank_collision_box;
	//Box* tank_head;
	//Box* tank_body;

	Group* tankBlend;
	ObjLoader *tankBodyBlend;
	ObjLoader *tankHeadBlend;

	bool carryingFlag = false;
	int flagNum;
	Flag* tankFlag;

	std::list<Projectile*> shots;
	std::list<Projectile*>::iterator it; //zkouska zatim

	glm::vec3 pos;
	glm::vec3 old_pos;
	glm::vec3 velocity = {0,0,0};
	float speed_x, speed_z;	//o kolik se posune tank na x a z
	float speed;	//const
	float turret_speed = 0.04;	//0.04
	float tank_body_return_speed = 0.01;

	void draw(Shader *shader, Camera *cam);
	void movement(double dt, Camera *followingCam, const int POCETBOXU, const int POCETPYRAMID, const int POCETPORTALU, const int POCETVLAJEK, Box *box[], Pyramid *pyramid[], Flag* flags[], Quad* borders[4], Teleport *portals[], Box *boxbox, const int world_size);
	void keyboardInput(int key, int action);
	void mouseInput(GLFWwindow* window, double mx, double dt, Camera* followingCam);
	void mouseClick(GLFWwindow * window, int button, int action, int mods);
	void bulletMovement(double dt, const int POCETBOXU,  const int POCETPYRAMID, const int POCETPORTALU, Box* box[], Pyramid* pyramid[], Teleport* portals[], const int world_size);
	void camera_adjust();
	void teleport(Teleport* portals[], const int POCETPORTALU);
	void jump(double dt);

private:
	bool w, s, a, d, shift;
};

#endif // PLAYER_H
