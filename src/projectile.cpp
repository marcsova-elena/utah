#include "projectile.h"
#include "box.h"
#include "math.h"


Projectile::Projectile(glm::vec3 shot_direction, glm::vec3 starting_pos, glm::vec3 angle)
{
	pos = starting_pos;
	shot_direct = shot_direction;
	projectile = new Box; //new Sphere

	projectile->rotate(angle); //nastav otoceni podle tanku
	//projectile->deltaRotate(90, 90, 90);
	projectile->setPosition(pos)->setScale(2);

	//idea - z externiho souboru se nacte, jestli chce hrac pouzivat hranate nebo kulate strely
	//stejne tak se nacte ze souboru velikost areny, coz bude nastavitelne
}

bool Projectile::move(const int world_size, double dt)
{
	/*
	 * Tady urcite bude nejaka super husta fyzika pohybu strely.
	 * Zatim jen prachobycejne nasobeni smeru a rychlosti.
	 */
	deltaShot = shot_speed * shot_direct * glm::vec3(dt, dt, dt);
	pos += deltaShot;
	projectile->setPosition(pos);

	return false;
}


