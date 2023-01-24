#include "flag.h"
#include "cloth.h"

Flag::Flag(Player *player) : Group()
{
	superPower = rand() % player->noPower + 1;
	flag_pole = new Cylinder(10);
	flag_cloth = new Cloth(10);
	flag_sphere = new Sphere(1);
	flag_pole->rotate(90, 0, 1, 0)->setScale(0.25, 0.25, 4)->setPosition(0, flag_pole->scale.z, 0);
	//flag_cloth->setScale(1.5, 1, 0)->setPosition(flag_pole->scale.x + flag_cloth->scale.x, flag_pole->scale.z + flag_pole->scale.z/1.5, 0);
	flag_cloth->setScale(2.3, 1, 1)->setPosition(flag_cloth->scale.x + flag_pole->scale.x/2, flag_pole->scale.z*2 - flag_cloth->scale.y - flag_sphere->scale.x/2, 0);
	flag_sphere->setScale(0.3, 0.3, 0.3)->setPosition(0, flag_pole->scale.z*2 - flag_sphere->scale.x/2, 0);

	this->add(flag_pole);
	this->add(flag_cloth);
	this->add(flag_sphere);

	hitbox = new Box();	//collision box kolem vlajky
	hitbox->scale.x = flag_pole->scale.x;
	hitbox->scale.z = flag_pole->scale.y;
	hitbox->scale.y = flag_pole->scale.z;
	hitbox->setPosition(0, hitbox->scale.y, 0);
	this->add(hitbox);
}
void Flag::drop(Player* player, double dt, int bottom)
{
	//doslova vlajku "vyhodi"
	static const glm::vec3 g = {0,0.3,0};	//5


	velocity -= g*glm::vec3(dt, dt, dt);
	this->move(velocity);

	if(this->position.y <= bottom)
	{
		this->position.y = bottom;	//kdyby vlajka propadla, vrat ji nahoru
		velocity.y = 0;
		temporarily_disabled = false;
		player->droppingFlagID.erase(player->droppingFlagID.begin());	//odstrani sebe z vektoru padajicich vlajek(mel by byt nejstarsi dropnuita vlajka)
	}
	//this->move(player->tank_body->scale.x + rand() % 5, 0 ,player->tank_body->scale.z + rand() % 5);
	player->carryingFlag = false;
}
