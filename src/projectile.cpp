#include "projectile.h"
#include "player.h"
#include "box.h"
#include "math.h"


Projectile::Projectile(glm::vec3 shot_direction, glm::vec3 starting_pos, GLfloat yaw, Player* player)
{
	pos = starting_pos;
	shot_direct = shot_direction;
	projectile = new Box; //new Sphere

	/*
	 * otoč střelu podle yaw (osa y), aby se to správně natočilo doprava a doleva, zbylé osy otoč
	 * o 45 stupňů (aby u tebe byl roh)
	 */
	projectile->rotate(45, 45, yaw);
	if(player->superPower == OBRISTRELY)
	{
		projectileSize = {3.0, 3.0, 3.0};
		pos.y += 4;
	}
	projectile->setPosition(pos)->setScale(projectileSize);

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
void Projectile::lightShader(Shader* shader, int n)	//posila informace pbr shaderu; strela je light source
{
	if(n > 63)	//limit pole v pbr fragu
		return;

	shader->changeVec3Array(pos, "lightPositions[%d]", n);
	shader->changeVec3Array(lightColor, "lightColors[%d]", n);
}

