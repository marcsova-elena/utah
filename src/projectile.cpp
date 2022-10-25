#include "projectile.h"
#include "box.h"
#include "math.h"


Projectile::Projectile(glm::vec3 shot_direction, glm::vec3 starting_pos)
{
	pos = starting_pos;
	shot_direct = shot_direction;
	projectile = new Sphere; //new Box

	projectile->setPosition(pos)->setScale(0.25);

	//idea - z externiho souboru se nacte, jestli chce hrac pouzivat hranate nebo kulate strely
	//stejne tak se nacte ze souboru velikost areny, coz bude nastavitelne


}
bool Projectile::outOfBoundary(const int world_size)
{
	if(fabs(pos.x) > world_size //strela vyletela z areny
	|| fabs(pos.z) > world_size)
	{
		return true;
	}
	return false;
}
bool Projectile::move(const int world_size, double dt)
{
	/*
	 * Tady urcite bude nejaka super husta fyzika pohybu strely.
	 * Zatim jen prachobycejne nasobeni smeru a rychlosti.
	 */
	pos += shot_speed * shot_direct * dt;
	projectile->setPosition(pos);

	/* možná hodit do player->bulletMovementu, at' můžu měnit, co se s tím dělá */
//	if(outOfBoundary(world_size + projectile->scale.x))	//kulka mimo svět
//	{
//		delete projectile;
//		return true;
//	}
	return false;
}


