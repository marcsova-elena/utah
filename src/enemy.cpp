#include "enemy.h"

Enemy::Enemy(const int POCETVLAJEK) : Player(POCETVLAJEK)
{

}
void Enemy::parseMessage(const char *enemy_info, glm::vec3& pos, float* tank_body_yaw, float* turret_yaw)	//gets variables out of a string containing floats
{
	if(sscanf(enemy_info, "%f, %f, %f, %f, %f", &pos.x, &pos.y, &pos.z, tank_body_yaw, turret_yaw) != 5)
	{
		printf("Error occured while reading floats from packet data. \n");
		return;
	}
}
void Enemy::parseShotsMessage(const char *enemy_shotsInfo)  //todo - add the n pointer skipping index, to check limits
{
	int shots_num;	//number of shots fired
	if(sscanf(enemy_shotsInfo, "%d\n", &shots_num) != 1)
	{
		printf("Failed to read the number of shots\n");
		return;
	}

	for(int i = 0;i < shots_num;i++)	//reads line by line information about each projectile
	{
        while(enemy_shotsInfo[0] != '\n')
			enemy_shotsInfo++;
		enemy_shotsInfo++;

		glm::vec3 shot_pos;
		sscanf(enemy_shotsInfo, "%f, %f, %f\n", &shot_pos.x, &shot_pos.y, &shot_pos.z);

		printf("%f %f %f\n", shot_pos.x, shot_pos.y, shot_pos.z);

		/* první argument je směr, druhej je startovní pozice */
		shots.push_back(new Projectile({
										   sin(glm::radians(turret->yaw)),
										   0,
										   cos(glm::radians(turret->yaw))
									   },
									   shot_pos, turret->yaw, superPower)); //pozor: globalni pozice shapu v groupe se nemeni. je to chyba, nebo vlastnost?
	}
}
void Enemy::movement(const char *enemy_info)	//enemy movement - jen teleportuje na souradnice v packetu
{
	glm::vec3 enemy_pos;
	float tank_body_yaw;
	float turret_yaw;
	parseMessage(enemy_info, enemy_pos, &tank_body_yaw, &turret_yaw);
	tank->setPosition(enemy_pos);
	tank_body->rotate(tank_body_yaw, 0, 0, 1);
	turret->rotate(turret_yaw, 0, 0, 1);
}
void Enemy::bulletMovement(const char *enemy_shotsInfo)
{
	/* Smaže všechny předchozí střely */
	if(shots.size())
	{
		for (std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
		{
			delete *it;
			it = shots.erase(it);
			it--;
		}
	}
	parseShotsMessage(enemy_shotsInfo);
}
