#ifndef ENEMY_H
#define ENEMY_H

#include "group.h"
#include "projectile.h"
#include "objloader.h"
#include "player.h"


class Enemy : public Player
{
public:
	Enemy(int id, const int POCETVLAJEK);

	int id;

	void parseMessage(const char* enemy_info, glm::vec3 &pos, float *tank_body_yaw, float *turret_yaw);
	void parseShotsMessage(const char* enemy_shotsInfo);
	void movement(const char *enemy_info);	//movement nepratel/ostatnich hracu
	void bulletMovement(const char *enemy_shotsInfo);
};

#endif // ENEMY_H
