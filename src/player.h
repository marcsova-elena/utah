#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include <vector>
#include "group.h"
#include "box.h"
#include "quad.h"
#include "pyramid.h"
#include "projectile.h"
#include "teleport.h"
#include "objloader.h"
#include "flag.h"
#include "enet.h"

//dobry schopnosti
#define SUPERSTRELA 1 /* střela prochází stěnama (defaultní střela zaniká při nárazu) */						    //HOTOVO
#define ODRAZSTRELA 2 /* střela se odráží od stěn*/																    //HOTOVO
#define RYCHLOST 3 /*  Tank is quick and nimble making it easier to dodge. */										//HOTOVO
#define PONORENI 4 /*  Tank burrows underground, impervious to normal shots, but can be steamrolled by anyone! */
#define NEVIDITELNOST 5 /*  Makes your tank invisible out-the-window. Still visible on radar. */					//HOTOVO *poznamka - check main
#define GENOCIDA 6 /*  Killing one tank kills that tank's whole team. */
#define NEVIDITELNASTRELA 7 /*  Your shots don't appear on other radars. Can still see them out window. */
#define PRCEK 8 /* tank is smoll*/																						//HOTOVO
#define GHOST 9 /*  Can drive through buildings. */																	    //HOTOVO
#define RYCHLOOTOCKA 10 /*  Tank turns faster. Good for dodging. */
#define RYCHLOSTRELA 11 /*  Shoots more often. Shells go faster but not as far. */
#define STIT 12 /*  Getting hit only drops flag. Flag flies an extra-long time. */
#define TLAKOVAVLNA 13 /* Firing destroys all tanks nearby. Don't kill teammates! Can kill tanks on/in buildings. */
#define STEALTH 14 /*  Tank is invisible on radar. Shots are still visible. Sneak up behind enemies! */
#define ZLODEJ 15 /*   Steal flags. Small and fast but can't kill. */
#define NIC 16 /*  You have found the useless flag. Use it wisely. */													//HOTOVO :D
#define KRIDLA 17 /*  Tank can drive in midair. */
#define HUBENY 26	/*  Tank is super thin. Very hard to hit from front but is normal size from side. Can get through small openings. */ //HOTOVO
#define OBRISTRELY 27	/* Makes your projectiles bigger and changes their collision boxes */
#define NAVIGOVANASTRELA 28

//spatny schopnosti
#define JENVLEVO 18 /*  Can't turn right. */																		    //HOTOVO
#define REVERSECONTROLS 19 /*  Tank driving controls are reversed. */													//HOTOVO
#define REVERSEONLY 20 /* Can't drive forward.  */																		//HOTOVO
#define NECOUVEJ 21 /*  Can't drive in reverse. */																		//HOTOVO
#define SLEPOTA 22 /*  Can't see out window. Radar still works. */						//MISSING: víc hráčů, abychom je mohli přestat kreslit
#define BARVOSLEPOTA 23 /*  Can't tell team colors. Don't shoot teammates! */			//MISSING: víc hráčů, abychom je mohli kreslit jinou barvou
#define RUSICKA 24 /*  Radar doesn't work. Can still see. */							//MISSING: radar
#define TLOUSTIK 25 /*  Tank becomes very large. Can't fit through teleporters. */										//HOTOVO

class Flag;

class Player
{

private:
	bool inAir = false;
	double deltaTurret = 0;
	int bottom = 0;
	double camera_angle = -0.2;
	bool camera_move = true;
	const float flagjumpheight = 30;	//konstanta velikosti skakani vlajky
public:
	double camera_limit = -0.5;
	Player(const int POCETVLAJEK);
	~Player();

	const bool blenderTank = false; //zvol si na začátku jestli chceš mít

	int id;	//ID hráče - používá se v multiplayeru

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
	Box* tank_collision_boxB; /* box na výpočet kolize tanku */

	glm::vec3 tank_originalscale;
	glm::vec3 tankB_originalscale;
	glm::vec3 tankB_collisionbscale;
	glm::vec3 tankB_headscale;
	glm::vec3 tankB_bodyscale;
	glm::vec3 tank_headscale = {1.75, 1, 2};
	glm::vec3 tank_bodyscale = {3, 0.75, 4};
	glm::vec3 tank_barrelscale = {0.4, 0.4, 3};

	//vlajky
	bool carryingFlag = false;
	bool dropping_flag = false;
	int flagNum;
	int superPower = 0; /* číslo tvé superschopnosti (vyber si, kterou chceš mít na začátku, správnej default by měl být 0) */
	int noPower = 27; /* počet výše definovaných superschopností */
	float tloustikScale = 3; /* kolikrát se zvětšíš, když jseš tlouštík */
	float prcekScale; /* kolikrát se zmenšíš, když jseš prcek */
	std::vector<int> droppingFlagID;	/*Vaby se droply vsechny vyhozene vlajky */

	std::list<Projectile*> shots;

	glm::vec3 pos;
	glm::vec3 old_pos;
	glm::vec3 velocity = {0,0,0};
	float speed_x, speed_z;	//o kolik se posune tank na x a z
	float speed;	//const
	float turret_speed = 0.04;	//0.04
	float tank_body_return_speed = 0.01;

	void dropFlag(Flag *flags[]);	//kdyz hrac stiskne q vyhodi equipnutou vlajku
	void flagLogic(double dt, Flag *flags[]);
	void movement(double dt);
	void transformation();
	void draw(Shader *shader, Camera *cam, bool isRadar = false);
	void update(double dt, Camera *followingCam, const int POCETBOXU, const int POCETPYRAMID,
				  const int POCETPORTALU, const int POCETVLAJEK, Box *box[], Pyramid *pyramid[],
				  Flag* flags[], Quad* borders[4], Teleport *portals[], Box* boxbox, const int world_size);
	void parseMessage(const char* enemy_info, glm::vec3 &pos, float *tank_body_yaw, float *turret_yaw);
	void parseShotsMessage(const char* enemy_shotsInfo);
	std::string formatMessage();
	void movement(const char *enemy_info);	//movement nepratel/ostatnich hracu
	void bulletMovement(const char *enemy_shotsInfo);
	void keyboardInput(int key, int action);
	void mouseInput(GLFWwindow* window, double mx, double dt, Camera* followingCam);
	void mouseClick(GLFWwindow * window, int button, int action, int mods);
	void bulletMovement(double dt, const int POCETBOXU,  const int POCETPYRAMID, const int POCETPORTALU,
						Box* box[], Pyramid* pyramid[], Quad *borders[], Teleport* portals[], Box* boxbox, std::list<Player *> enemies,
						const int world_size);
	void camera_adjust();
	void teleport(Teleport* portals[], const int POCETPORTALU);
	void jump(double dt);
	void kolize(Box *box[], Pyramid *pyramid[], Flag *flags[], Quad *borders[], Teleport *portals[], Box *boxbox, const int POCETBOXU, const int POCETPYRAMID, const int POCETPORTALU, const int POCETVLAJEK);
private:
	bool w, s, a, d, shift, t, q;
};

#endif // PLAYER_H
