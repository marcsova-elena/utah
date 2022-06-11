#include "projectile.h"
#include "sphere.h"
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
void Projectile::draw(Shader* shader, Camera* cam)
{
	projectile->draw(shader, cam);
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
bool Projectile::move(const int world_size)
{
	/*
	 * Tady urcite bude nejaka super husta fyzika pohybu strely.
	 * Zatim jen prachobycejne nasobeni smeru a rychlosti.
	 */
	pos += shot_speed*shot_direct;
	projectile->setPosition(pos);
	if(outOfBoundary(world_size + projectile->scale.x))	//kulka mimo svět
	{
		delete projectile;
		return true;
	}
	return false;
}













