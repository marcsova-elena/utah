#ifndef FLAG_H
#define FLAG_H

#include "cylinder.h"
#include "quad.h"
#include "group.h"
#include "sphere.h"
#include "box.h"
#include "cloth.h"
#include "player.h"

class Flag : public Group
{
public:
	Flag(Player* player);
	Cylinder* flag_pole;
	Cloth* flag_cloth;
	Sphere* flag_sphere;
	glm::vec3 pos;
	glm::vec3 velocity = {0,0,0};
	int superPower;
	bool temporarily_disabled = false;	//na chvili vypne detekci kolize s danym hracem (zatim se vsemi) aby mohla nastat vyhazovaci animace
	int clothDetail = 10; //10

	Box* hitbox;

	void drop(Player *player, double dt, int bottom);
};

#endif // FLAG_H
