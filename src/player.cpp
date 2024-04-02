#include "player.h"
#include "projectile.h"
#include "sat.h"

Player::Player(const int POCETVLAJEK)
{
/* --------------------------------- když je tank z boxů ---------------------------------------------- */

		tank = new Group();
		turret = new Group(); //horní část (= hlava + hlaveň)
		tank_head = new Box(); //hlava
		tank_body = new Box(); //tělo - spodní kolize
		tank_barrel = new Box(); //hlaveň
		tank_head->setPosition(0, 2.5, 0)->setScale(tank_headscale);
		tank_body->setPosition(0, 0.75, 0)->setScale(tank_bodyscale);
		tank_barrel->setPosition(0, 2.25, 5)->setScale(tank_barrelscale);
		tank->add(tank_body);
		turret->add(tank_head);
		turret->add(tank_barrel);
		tank->add(turret);
		tank->setPosition(0, 0, 0);
		tank_originalscale = tank->scale;


/* --------------------------------- když je tank z Blenderu ---------------------------------------------- */
		tankB = new Group();
		turretB = new Group(); //horní část (= hlava + hlaveň)
		tank_headB = new ObjLoader("data/blender/tank_vrsek.obj"); //hlava
		tank_bodyB = new ObjLoader("data/blender/tank_spodek.obj"); //tělo - spodní kolize
		tank_collision_boxB = new Box();

		/* naškáluj collision box do rozměrů tanku */
		tank_collision_boxB->setPosition(0, (2.55) / 2, 0)->setScale(5.77121 / 2, (2.55) / 2, 10.3546 / 2);
		tank_headB->setPosition(0, 0, 0);
		tankB->add(tank_bodyB);
		tankB->add(tank_collision_boxB);
		turretB->add(tank_headB);
		tankB->add(turretB);
		tankB->setPosition(0, 0, 0);
		tankB_originalscale = tankB->scale;
		tankB_collisionbscale = tank_collision_boxB->scale;
		tankB_headscale = tank_headB->scale;
		tankB_bodyscale = tank_bodyB->scale;

		droppingFlagID.reserve(POCETVLAJEK);
		q = w = s = a = d = shift = t = false;

}
Player::~Player()
{
	delete tank;
	delete tankB;
}
void Player::dropFlag(Flag *flags[])
{
	droppingFlagID.push_back(flagNum);
	dropping_flag = true;
	if(flags[flagNum]->velocity.y == 0)
		flags[flagNum]->velocity = {0, flagjumpheight, 0};	//peclive vybrana konstanta - nemenit
	flags[flagNum]->temporarily_disabled = true;	//aby ji hrac ihned nesebral
	superPower = 0;
	if((tank->scale != tank_originalscale) || (tankB->scale != tankB_originalscale))	//po vyhozeni vlajky vrati tanku originalni rozmery
	{
		//Blender tank
		if(blenderTank)
		{
			tankB->setScale(tankB_originalscale);
			tank_collision_boxB->setScale(tankB_collisionbscale);
		}
		else
			tank->setScale(tank_originalscale);
	}
	if(tank_headB->scale != tankB_headscale || tank_bodyB->scale != tankB_bodyscale)	//Blender tank vraceni velikosti
	{
		tank_headB->scale = tankB_headscale;
		tank_bodyB->scale = tankB_bodyscale;
		tank_collision_boxB->setScale(tankB_collisionbscale);
	}
	if(tank_head->scale != tank_headscale || tank_body->scale != tank_bodyscale)	//Blender tank vraceni velikosti
	{
		tank_head->scale = tank_headscale;
		tank_body->scale = tank_bodyscale;
		tank_barrel->scale = tank_barrelscale;
	}
}
void Player::flagLogic(double dt, Flag *flags[])
{
	/*	Vyhození vlajky	*/
	if(q && carryingFlag)
	{
		dropFlag(flags);
	}
	if(droppingFlagID.empty())
		dropping_flag = false;
	if(dropping_flag)	//updatuje animaci vyhozeni vlajky - - musi se projet for cyklem aby dopadly vsechny vyhozene vlajky
	{
		for(auto i : droppingFlagID)
			flags[i]->drop(this, dt, bottom);
	}
	//kdyz hrac ma vlajku vlajka se hybe s nim
	if(carryingFlag)
	{
		flags[flagNum]->setPosition(pos);
	}
}
void Player::movement(double dt)
{
	if(t) pos = {0, 0, 0}; //vrat se na start

	if(shift)	//zpomaleni shiftem
	{
		speed = 20;	//20
	}
	else
		speed = 40;	//40

	if(superPower == RYCHLOST)
		speed *= 1.3;

	if(blenderTank)
	{
		speed_x = speed * dt * sin(glm::radians(tank_bodyB->yaw));
		speed_z = speed * dt * cos(glm::radians(tank_bodyB->yaw));
	}
	else
	{
		speed_x = speed * dt * sin(glm::radians(tank_body->yaw));
		speed_z = speed * dt * cos(glm::radians(tank_body->yaw));
	}

	/* [W] = normálně jízda dopředu, když obrácené ovládání, tak jízda dopředu při stisknutí opačné klávesy, když můžeš jen dozadu, tak nic*/
	if((w && superPower != REVERSECONTROLS) || (s && superPower == REVERSECONTROLS) && superPower != REVERSEONLY)
	{
		pos.x += speed_x;
		pos.z += speed_z;
	}
	/* [S] = normálně jízda dozadu, když obrácené ovládání, tak jízda dozadu při stisknutí opačné klávesy, když necouvej, tak nic*/
	if((s && superPower != REVERSECONTROLS) || (w && superPower == REVERSECONTROLS) && superPower != NECOUVEJ)
	{
		pos.x -= speed_x;
		pos.z -= speed_z;
	}

	/* směr a rychlost otáčení tanku */
	int rotate_dir = 150 * dt; /* 1 */	//todo: udelat to jako promennou, u me na pocitaci to nejde

	/* když couváš, otáčej na druhou stranu */
	if(s && !w){
		rotate_dir *= -1;
	}

	/* rotace tela tanku pri stisku a ci d*/
	/* [D] = normálně otočení doprava, když obrácené ovládání, tak otočení doprava při zmáčknutí opačné klávesy, když můžeš jen vlevo, tak nic */
	if((d && superPower != REVERSECONTROLS) || (a && superPower == REVERSECONTROLS) && superPower != JENVLEVO)
	{
		if(blenderTank)
		{
			tank_bodyB->deltaRotate(0, 0, -1 * rotate_dir);
			tank_collision_boxB->deltaRotate(0, 0, -1 * rotate_dir);
		}
		else
			tank_body->deltaRotate(0, 0, -1 * rotate_dir);
	}
	/* [A] = normálně otočení doleva, když obrácené ovládání, tak otočení doleva při zmáčknutí opačné klávesy */
	if((a && superPower != REVERSECONTROLS) || (d && superPower == REVERSECONTROLS))
	{
		if(blenderTank)
		{
			tank_bodyB->deltaRotate(0, 0, 1 * rotate_dir);
			tank_collision_boxB->deltaRotate(0, 0, 1 * rotate_dir);
		}
		else
			tank_body->deltaRotate(0, 0, 1 * rotate_dir);
	}

	/* posuň polohu o poslední změnu polohy */
	if(blenderTank)
	{
		tankB->setPosition(pos*dt);
	}
	else
		tank->setPosition(pos*dt);

	//camera_adjust();

	//je dobre, aby jump byl pred testovanim kolizi
	jump(dt);

}
void Player::transformation()	//vola se kdyz hrac sebere vlajku, checkuje jestli se nema neco skalovat
{
	/*	superpowerky měnící velikost tanku	*/
	if(superPower == TLOUSTIK)
	{
		if(blenderTank)
		{
			/* když škáluješ celou groupu (jen v jednom rozměru) , tak se to deformuje */
			//tank_bodyB->setScale(tloustikScale, 1.0, 1.0);
			//tank_headB->setScale(tloustikScale, 1.0, 1.0);
			//tank_collision_boxB->setScale(tloustikScale, 1.0, 1.0);
			tankB->setScale(tloustikScale, 1.0, tloustikScale);
		}
		else
		{
			tank->setScale(tloustikScale, 1.0, tloustikScale);
		}
	}

	if(superPower == PRCEK)	//zmenší velikost
	{
		prcekScale = 1/3.0;
		if(blenderTank)
		{
			tankB->setScale(prcekScale, 1.0, prcekScale);
		}
		else
		{
			tank->setScale(prcekScale, 1.0, prcekScale);
		}
	}

	if(superPower == HUBENY)	//udělá velice tenkým z jedné strany
	{
		float thinscale = 0.01;
		if(blenderTank)
		{
			/* když škáluješ celou groupu tank v jednom rozměru, tak se to deformuje */
			tank_bodyB->setScale(thinscale, 1.0, 1.0);
			tank_headB->setScale(thinscale, 1.0, 1.0);
			tank_collision_boxB->setScale(thinscale, 1.0, 1.0);
		}
		else
		{
			tank->setScale(3, 1.5, 3);
			tank_body->setScale(thinscale, 1.0, 1.0);
			tank_head->setScale(thinscale, 1.0, 1.0);
			tank_barrel->setScale(thinscale, 1.0, 1.0);
		}
	}
}
void Player::draw(Shader* shader, Camera* cam, bool isRadar)
{
	if(superPower != NEVIDITELNOST || isRadar)
	{
		if(blenderTank)
		{
			tank_headB->draw(shader, cam);
			tank_bodyB->draw(shader, cam);
			//tankB->draw(shader, cam); //kdyby se kreslil celej tank, tak to kresli i collision box, coz nechceme
		}
		else
			tank->draw(shader, cam);

		//tank_collision_box->draw(shader, cam);
	}
}
void Player::update(double dt, Camera *followingCam, const int POCETBOXU, const int POCETPYRAMID, const int POCETPORTALU, const int POCETVLAJEK,
					  Box *box[], Pyramid *pyramid[], Flag *flags[], Quad *borders[], Teleport *portals[], Box *boxbox, const int world_size)
{
	/*	Input & tank movement	*/
	movement(dt);

	/* Logika spojena s tankem a vlajkama */
	flagLogic(dt, flags);

	/* Kolize */
	kolize(box, pyramid, flags, borders, portals, boxbox, POCETBOXU, POCETPYRAMID, POCETPORTALU, POCETVLAJEK);

	followingCam->playerFollow(this, camera_move? camera_angle:camera_limit);

}
void Player::parseMessage(const char *enemy_info, glm::vec3& pos, float* tank_body_yaw, float* turret_yaw)	//gets variables out of a string containing floats
{
	if(sscanf(enemy_info, "%f, %f, %f, %f, %f", &pos.x, &pos.y, &pos.z, tank_body_yaw, turret_yaw) != 5)
	{
		printf("Error occured while reading floats from packet data. \n");
		return;
	}
}
void Player::parseShotsMessage(const char *enemy_shotsInfo)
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
									   shot_pos, turret->yaw, this)); //pozor: globalni pozice shapu v groupe se nemeni. je to chyba, nebo vlastnost?
	}
}
std::string Player::formatMessage()
{
	char info[250];
	if(blenderTank)
		sprintf(info, "t %f, %f, %f, %f, %f", pos.x, pos.y, pos.z, tank_bodyB->yaw, turretB->yaw);
	else
		sprintf(info, "t %f, %f, %f, %f, %f", pos.x, pos.y, pos.z, tank_body->yaw, turret->yaw);
	return info;
}
void Player::movement(const char *enemy_info)	//enemy movement - jen teleportuje na souradnice v packetu
{
	glm::vec3 enemy_pos;
	float tank_body_yaw;
	float turret_yaw;
	parseMessage(enemy_info, enemy_pos, &tank_body_yaw, &turret_yaw);
	tank->setPosition(enemy_pos);
	tank_body->rotate(tank_body_yaw, 0, 0, 1);
	turret->rotate(turret_yaw, 0, 0, 1);
}
void Player::bulletMovement(const char *enemy_shotsInfo)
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
void Player::keyboardInput(int key, int action)
{
	//wsad - pohyb
	if(key == GLFW_KEY_W && action == GLFW_PRESS) w = true;
	if(key == GLFW_KEY_W && action == GLFW_RELEASE) w = false;

	if(key == GLFW_KEY_S && action == GLFW_PRESS) s = true;
	if(key == GLFW_KEY_S && action == GLFW_RELEASE) s = false;

	if(key == GLFW_KEY_A && action == GLFW_PRESS) a = true;
	if(key == GLFW_KEY_A && action == GLFW_RELEASE) a = false;

	if(key == GLFW_KEY_D && action == GLFW_PRESS) d = true;
	if(key == GLFW_KEY_D && action == GLFW_RELEASE) d = false;

	if(key == GLFW_KEY_LEFT_SHIFT && action == GLFW_PRESS) shift = true;
	if(key == GLFW_KEY_LEFT_SHIFT && action == GLFW_RELEASE) shift = false;

	if(key == GLFW_KEY_T && action == GLFW_PRESS) t = true;
	if(key == GLFW_KEY_T && action == GLFW_RELEASE) t = false;

	if(key == GLFW_KEY_Q && action == GLFW_PRESS) q = true;
	if(key == GLFW_KEY_Q && action == GLFW_RELEASE) q = false;

	if(key == GLFW_KEY_SPACE && action == GLFW_PRESS)	//skok tanku
	{
		if(velocity.y == 0)
			velocity = {0, 50, 0};
	}

}

void Player::mouseInput(GLFWwindow *window, double mx, double dt, Camera *followingCam)
{
	/* ziskani velikosti okna */
	int width;
	glfwGetWindowSize(window, &width, NULL);

	mx = -mx;
	mx = (mx - width/2) * turret_speed;  //pohnuti od stredu obrazovky

	if(blenderTank)
		turretB->deltaRotate(0, 0, mx - deltaTurret);
	else
		turret->deltaRotate(0, 0, mx - deltaTurret);

	deltaTurret = mx;
	followingCam->playerFollow(this, camera_move? camera_angle:camera_limit);
}

void Player::mouseClick(GLFWwindow * window, int button, int action, int mods){
	if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
	{
		float scaleFactor = superPower == TLOUSTIK ? tloustikScale : superPower == PRCEK ? prcekScale : 1;
		if(blenderTank)
		{
			/* shift posouvá počáteční umístění střely na konec hlavně */
			glm::vec3 shift = {sin(glm::radians(turretB->yaw)) * 11.5, 3.05 * scaleFactor, cos(glm::radians(turretB->yaw)) * 11.5};

			/* první argument je směr, druhej je startovní pozice */
			shots.push_back(new Projectile({
											   sin(glm::radians(turretB->yaw)),
											   0,
											   cos(glm::radians(turretB->yaw))
										   },
										   tankB->position + shift, turretB->yaw, this)); //pozor: globalni pozice shapu v groupe se nemeni. je to chyba, nebo vlastnost?
		}
		else
		{
			glm::vec3 shift = {sin(glm::radians(turret->yaw)), tank_barrel->position.y * scaleFactor, cos(glm::radians(turret->yaw))};

			shift.x *= tank_body->scale.z * 2 + tank_head->scale.z;
			shift.z *= tank_body->scale.z * 2 + tank_head->scale.z;

			/* první argument je směr, druhej je startovní pozice */
			shots.push_back(new Projectile({
											   sin(glm::radians(turret->yaw)),
											   0,
											   cos(glm::radians(turret->yaw))
										   },
										   tank->position + shift, turret->yaw, this)); //pozor: globalni pozice shapu v groupe se nemeni. je to chyba, nebo vlastnost?
		}
	}
}
void Player::camera_adjust(){
	if(camera_angle < camera_limit){
		camera_angle += camera_limit/camera_angle;
	}
	if(abs(camera_angle - camera_limit) < 0.1) camera_move = false;
}

void Player::jump(double dt)
{
	/* chybi vysvetleni, g je asi gravitace? kdyz jses prcek, tak jses lehci a skaces vys, kdyz jsi fatty, tak naopak */
	//static const glm::vec3 g = {0, 1 * superPower == TLOUSTIK ? 2.0 : superPower == PRCEK ? 1 / 2.0 : 1, 0};	//5
	static const glm::vec3 g = {0, 40, 0};

	velocity -= g * dt;
	pos += velocity * dt;

	if(pos.y <= bottom)
	{
		pos.y = bottom;	//kdyby hrac propadl vrat ho nahoru
		velocity.y = 0;
	}
	if(blenderTank)
	{
		tankB->setPosition(pos);
	}
	else
		tank->setPosition(pos);
}

//jak se maj chovat kulky před teleportem a hranicí?
void Player::bulletMovement(double dt, const int POCETBOXU,  const int POCETPYRAMID, const int POCETPORTALU,
							Box* box[], Pyramid* pyramid[], Quad *borders[], Teleport* portals[], Box* boxbox,
							std::list<Player*> enemies, const int world_size)
{
	/* samostatnej pohyb */
    for(std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
	{
		(*it)->move(world_size, dt);
		/*	Teleportace kulek	*/
		for(int i = 0;i < POCETPORTALU;i++)
		{
			glm::vec3 dist = portals[i]->position - (*it)->pos;

			if((dist.x * dist.x + dist.z * dist.z) < pow(portals[i]->radius, 2) && pos.y < portals[i]->scale.y)	//pythagorovka
			{
				float d1 = portals[i]->distance((*it)->pos);	//vzdalenost stredu kulky od primky tvorici portal
				float d2 = portals[i]->distance((*it)->pos + (*it)->deltaShot);	//kulka po framu
				if((d1 < 0 && d2 > 0) || (d1 > 0 && d2 < 0))	//jestli je kulka po posunu za portalem (z obou stran)
				{
					(*it)->pos += portals[i]->connectedPortal->position - portals[i]->position;
					(*it)->shot_direct = glm::vec3(sin(glm::radians(portals[i]->connectedPortal->yaw)), (*it)->shot_direct.y, cos(glm::radians(portals[i]->connectedPortal->yaw)));
					//(*it)->rotate(tank_body->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
				}
			}
		}
	}

	/* kolize střel s boxy */
	for (int i = 0; i < POCETBOXU; i++)
        for (std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
			if(areColliding(box[i]->getOBB(), (*it)->projectile->getOBB()))
			{
				/* střela se odráží od stěn */
				if(superPower == ODRAZSTRELA)
				{
					(*it)->shot_direct = glm::reflect((*it)->shot_direct, glm::normalize(collisionAxis(box[i]->getOBB(), (*it)->projectile->getOBB())));
				}

				/* když superstřela, tak procházej boxama (tj. nic nedělej), jinak zanikni při nárazu */
				else if(superPower != SUPERSTRELA)
				{
					delete *it;
					it = shots.erase(it);
					it--;
				}
			}

	/* kolize střel s boxboxem*/
        for (std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
			if(areColliding(boxbox->getOBB(), (*it)->projectile->getOBB()))
			{
				/* střela se odráží od stěn */
				if(superPower == ODRAZSTRELA)
				{
					(*it)->shot_direct = glm::reflect((*it)->shot_direct, glm::normalize(collisionAxis(boxbox->getOBB(), (*it)->projectile->getOBB())));
				}

				/* když superstřela, tak procházej boxama (tj. nic nedělej), jinak zanikni při nárazu */
				else if(superPower != SUPERSTRELA)
				{
					delete *it;
					it = shots.erase(it);
					it--;
				}
			}

	/* kolize střel s pyramidami */
	for (int i = 0; i < POCETPYRAMID; i++)
        for (std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
			if(areColliding(pyramid[i]->getOBP(), (*it)->projectile->getOBB()))
			{
				/* střela se odráží od stěn */
				if(superPower == ODRAZSTRELA) //střela se odráží od stěn
				{
					(*it)->shot_direct = glm::reflect((*it)->shot_direct, glm::normalize(collisionAxis(pyramid[i]->getOBP(), (*it)->projectile->getOBB())));
				}

				/* když superstřela, tak procházej boxama (tj. nic nedělej), jinak zanikni při nárazu */
				else if(superPower != SUPERSTRELA)
				{
					delete *it;
					it = shots.erase(it);
					it--;
				}
			}

	/* kolize střel s hranicemi */
	for(int i = 0; i < 4; i++)	//se zdmi areny
        for (std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
			if(areColliding(borders[i]->getOBB(true), (*it)->projectile->getOBB()))
			{
				/* střela se odráží od stěn */
				if(superPower == ODRAZSTRELA) //střela se odráží od stěn
				{
					(*it)->shot_direct = glm::reflect((*it)->shot_direct, glm::normalize(collisionAxis(borders[i]->getOBB(true), (*it)->projectile->getOBB())));
				}

				else /* i při superstřele maž */
				{
					delete *it;
					it = shots.erase(it);
					it--;
				}
			}

	/* kolize střel s nepřáteli */
    for (std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
	{
		for(auto i : enemies)
			if((blenderTank && areColliding(i->tank_collision_boxB->getOBB(), (*it)->projectile->getOBB())) ||
				areColliding(i->tank_body->getOBB(), (*it)->projectile->getOBB()))
			{
				printf("au\n");
			}
	}

	/* pokud střela vyletí hodně vysoko -> znič střelu */
    for (std::list<Projectile*>::iterator it = shots.begin(); it != shots.end(); it++)
		if((*it)->projectile->position.y > 50)
		{
			delete *it;
			it = shots.erase(it);
			it--;
		}


}
void Player::teleport(Teleport *portals[], const int POCETPORTALU)	//teleportace tanku skrz portal
{
	for(int i = 0;i < POCETPORTALU;i++)
	{
		glm::vec3 dist = portals[i]->position - pos;	//vzdalenost stredu portalu a stredu tanku

		if((dist.x * dist.x + dist.z * dist.z) < 36 && pos.y < portals[i]->scale.y)	//pythagorovka	//POCITA SE, ZE SCALE PORTALU JE STEJNA NA XYZ
		{
			float d1 = portals[i]->distance(pos);	//vzdalenost stredu tanku od primky tvorici portal
			float d2 = portals[i]->distance(pos + glm::vec3(speed_x, 0, speed_z));	//tank po framu
			if((d1 < 0 && d2 > 0) || (d1 > 0 && d2 < 0))	//jestli je tank po posunu za portalem (z obou stran)
			{
				/* tank projel portálem a je teleportován */
				pos = portals[i]->connectedPortal->position;

				portals[i]->revealed = true;	//hráč teď na minimapě vidí, že jsou tyto portály propojeny
				portals[i]->connectedPortal->revealed = true;

				if(blenderTank)
				{
					tank_bodyB->rotate(tank_body->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
					turretB->rotate(turretB->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
					tank_collision_boxB->rotate(tank_collision_boxB->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
				}
				else
				{
					tank_body->rotate(tank_body->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
					turret->rotate(turret->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
				}
			}
		}
	}
}
void Player::kolize(Box *box[], Pyramid *pyramid[], Flag *flags[], Quad *borders[], Teleport *portals[], Box *boxbox,
					const int POCETBOXU, const int POCETPYRAMID, const int POCETPORTALU, const int POCETVLAJEK)
{
	/* použij ten velkej box na výpočet kolizí ikdyž kreslíš tank x použij tělo tanku, když je to krychle */
	OBB tankOBB = blenderTank ? tank_collision_boxB->getOBB() : tank_body->getOBB();

	for(int i = 0;i < POCETPORTALU;i++)	//kolize s hranami portalu
	{
		std::array<OBB, 3> portalOBB = portals[i]->getOBB();
		for(int j = 0;j < 3;j++)
		{
			if(areColliding(portalOBB[j], tankOBB) && superPower != GHOST)
			{
				pos += collisionAxis(portalOBB[j], tankOBB);

				if(blenderTank)
				{
					tankB->setPosition(pos);
					tankOBB = tank_collision_boxB->getOBB();
				}
				else
				{
					tank->setPosition(pos);
					tankOBB = tank_body->getOBB();
				}
			}
		}
	}

	teleport(portals, POCETPORTALU);	//teleportace skrz portal

	/*?????*/
	old_pos = pos;
	for(int i = 0;i < POCETBOXU;i++)	//s boxy
	{
		if(areColliding(box[i]->getOBB(), tankOBB) && superPower != GHOST)
		{
			pos += collisionAxis(box[i]->getOBB(), tankOBB);

			if(blenderTank)
			{
				tankB->setPosition(pos);
				tankOBB = tank_collision_boxB->getOBB();
			}
			else
			{
				tank->setPosition(pos);
				tankOBB = tank_body->getOBB();
			}
		}
	}

	/* nastavi zrychleni na 0 kdyz je hrac na krychli */
	if(old_pos.y < pos.y)
	{
		velocity.y = 0;
	}


	for(int i = 0; i < POCETPYRAMID; i++)	//s pyramidami
	{
		if(areColliding(pyramid[i]->getOBP(), tankOBB) && superPower != GHOST)
		{
			pos += collisionAxis(pyramid[i]->getOBP(), tankOBB);

			if(blenderTank)
			{
				tankB->setPosition(pos);
				tankOBB = tank_collision_boxB->getOBB();
			}
			else
			{
				tank->setPosition(pos);
				tankOBB = tank_body->getOBB();
			}
		}
	}

	for(int i = 0; i < 4; i++)	//se zdmi areny
		if(areColliding(borders[i]->getOBB(true), tankOBB))
		{
			pos += collisionAxis(borders[i]->getOBB(), tankOBB);

			if(blenderTank)
			{
				tankB->setPosition(pos);
				tankOBB = tank_collision_boxB->getOBB();
			}
			else
			{
				tank->setPosition(pos);
				tankOBB = tank_body->getOBB();
			}
		}

	if(areColliding(boxbox->getOBB(), tankOBB) && superPower != GHOST)	// s kovovou krabici
	{
		pos += collisionAxis(boxbox->getOBB(), tankOBB);

		if(blenderTank)
		{
			tankB->setPosition(pos);
			tankOBB = tank_collision_boxB->getOBB();
		}
		else
		{
			tank->setPosition(pos);
			tankOBB = tank_body->getOBB();
		}
	}

	for(int i = 0;i < POCETVLAJEK; i++)	//s vlajkami
	{
		if(areColliding(flags[i]->hitbox->getOBB(), tankOBB) && !flags[i]->temporarily_disabled)	//hráč sebral vlajku
		{
			carryingFlag = true;
			flagNum = i;
			superPower = flags[i]->superPower;
			transformation();
		}
	}
}
