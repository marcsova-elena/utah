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
	double camera_angle = -0.2;
	bool camera_move = true;
public:
	double camera_limit = -0.5;
	Player();
	~Player();

	const bool blenderTank = false; //zvol si na začátku jestli chceš mít

	/* když je tank ze 3 boxů */
	Group* tank;
	Group* turret; /* horní část (= hlava + hlaveň) */
	Box* tank_head; /* hlava */
	Box* tank_body; /* tělo - spodní kolize */
	Box* tank_barrel; /* hlaveň */

	/* když je tank model z Blenderu */
	Group* tankB;
	Group* turretB; /*horní část (= hlava + hlaveň) */
	ObjLoader* tank_headB; /* hlava */
	ObjLoader* tank_bodyB; /* tělo - spodní kolize */
	Box* tank_collision_boxB; //box na výpočet kolize tanku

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
	bool w, s, a, d, shift, t;
};

#endif // PLAYER_H
