#include "player.h"
#include "projectile.h"
#include "sat.h"

Player::Player()
{
//	tank = new Group();
//	turret = new Group(); //horní část (= hlava + hlaveň)
//	tank_head = new Box(); //hlava
//	tank_body = new Box(); //tělo - spodní kolize
//	tank_barrel = new Box(); //hlaveň
//	tank_head->setPosition(0, 2.5, 0)->setScale(1.75, 1, 2);
//	tank_body->setPosition(0, 0.75, 0)->setScale(3, 0.75, 4);
//	tank_barrel->setPosition(0, 2.25, 5)->setScale(0.4, 0.4, 3);
//	tank->add(tank_body);
//	turret->add(tank_head);
//	turret->add(tank_barrel);
//	tank->add(turret);
//	tank->setPosition(0, 0, 0);
//	w = s = a = d = shift = false;


	tank = new Group();
	turret = new Group(); //horní část (= hlava + hlaveň)
	tank_head = new ObjLoader("data/blender/tank_vrsek.obj"); //hlava
	tank_body = new ObjLoader("data/blender/tank_spodek.obj"); //tělo - spodní kolize
	tank_collision_box = new Box();

	/* naškáluj collision box do rozměrů tanku */
	tank_collision_box->setPosition(0, (2.55 /*+ 1.45432*/) / 2, 0)->setScale(5.77121 / 2, (2.55 /*+ 1.45432*/) / 2, 10.3546 / 2);
	tank_head->setPosition(0, 0, 0);
	tank->add(tank_body);
	turret->add(tank_head);
	tank->add(turret);
	tank->setPosition(0, 0, 0);
	w = s = a = d = shift = false;


}
Player::~Player()
{
	delete tank;
	delete tank_collision_box;
}
void Player::draw(Shader* shader, Camera* cam)
{
	tank->draw(shader, cam);
	//tank_collision_box->draw(shader, cam);
}
void Player::movement(double dt, Camera *followingCam, const int POCETBOXU, const int POCETPYRAMID, const int POCETPORTALU,Box* box[],
					  Pyramid* pyramid[], Quad* borders[4], Teleport* portals[], const int world_size)
{
	if(shift)	//zpomaleni shiftem
	{
		speed = 20;
	}
	else
		speed = 40;

	speed_x = speed * dt * sin(glm::radians(tank_body->yaw));
	speed_z = speed * dt * cos(glm::radians(tank_body->yaw));

	if(w)
	{
		pos.x += speed_x;
		pos.z += speed_z;
	}
	if(s)
	{
		pos.x -= speed_x;
		pos.z -= speed_z;
	}

	int rotate_dir = 1;

	if(s && !w){
		rotate_dir = -1;
	}

	/* rotace tela tanku pri stisku a ci d*/
	if(d)
	{
		tank_body->deltaRotate(0, 0, -1 * rotate_dir);
		tank_collision_box->deltaRotate(0, 0, -1 * rotate_dir);
	}
	if(a)
	{
		tank_body->deltaRotate(0, 0, 1 * rotate_dir);
		tank_collision_box->deltaRotate(0, 0, 1 * rotate_dir);
	}
	tank->setPosition(pos);
	tank_collision_box->setPosition(pos);

	float posy = pos.y; //ulozeni pozice tanku po stisknuti wsad - muze byt ve stene

	/*kolize*/
	OBB tankOBB = tank_collision_box->getOBB(); //použij ten velkej box na výpočet kolizí ikdyž kreslíš tank
	for(int i = 0;i < POCETPORTALU;i++)	//kolize s hranami portalu
	{
		std::array<OBB, 3> portalOBB = portals[i]->getOBB();
		for(int j = 0;j < 3;j++)
		{
			if(areColliding(portalOBB[j], tankOBB))
			{
				pos += collisionAxis(portalOBB[j], tankOBB);
//				tank->setPosition(pos);
//				tank_collision_box->setPosition(pos);
			}
		}
	}

	teleport(portals, POCETPORTALU);	//teleportace skrz portal

	for(int i = 0;i < POCETBOXU;i++)	//s boxy
		if(areColliding(box[i]->getOBB(), tankOBB))
		{
			pos += collisionAxis(box[i]->getOBB(), tankOBB);
//			tank->setPosition(pos);
//			tank_collision_box->setPosition(pos);

		}
	for(int i = 0; i < POCETPYRAMID; i++)	//s pyramidami
		if(areColliding(pyramid[i]->getOBP(), tankOBB))
		{
			pos += collisionAxis(pyramid[i]->getOBP(), tankOBB);
//			tank->setPosition(pos);
//			tank_collision_box->setPosition(pos);
		}

	for(int i = 0; i < 4; i++)	//se zdmi areny
		if(areColliding(borders[i]->getOBB(true), tankOBB))
		{
			pos += collisionAxis(borders[i]->getOBB(), tankOBB);
//			tank_collision_box->setPosition(pos);
//			tank->setPosition(pos);

		}

	//fyzika stani na telesech
	if(inAir && velocity.y < 0 && posy < pos.y)
	{
		inAir = false;
		velocity.y = 0;
	}
	else if(!inAir && pos.y > 0 && posy == pos.y)
	{
		inAir = true;
		velocity.y = 0;
	}

	jump(dt);

	//update pozice - posunuti tanku ve hre
	tank->setPosition(pos);
	tank_collision_box->setPosition(pos);

	followingCam->playerFollow(this);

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

	if(key == GLFW_KEY_SPACE && action == GLFW_PRESS)
	{
		if(!inAir)	//zabrani letani
		{
			inAir = true;
			velocity = {0,2,0};
		}
	}

}

void Player::mouseInput(GLFWwindow *window, double mx, double dt, Camera *followingCam)
{
	/* ziskani velikosti okna */
	int width;
	glfwGetWindowSize(window, &width, NULL);

	mx = -mx;
	mx = (mx - width/2) * turret_speed;  //pohnuti od stredu obrazovky
	turret->deltaRotate(0, 0, mx - deltaTurret);
	deltaTurret = mx;
	followingCam->playerFollow(this);
}

void Player::mouseClick(GLFWwindow * window, int button, int action, int mods){
	if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
	{

		glm::vec3 shift = {0, tank_head->position.y, 0};
		shots.push_back(new Projectile({
											sin(glm::radians(turret->yaw)),
											0,
											cos(glm::radians(turret->yaw))
									   },
											tank->position + shift)); //pozor: globalni pozice shapu v groupe se nemeni. je to chyba, nebo vlastnost?
	}
}

void Player::jump(double dt)
{
	static const glm::vec3 g = {0,2,0};	//5

	if(!inAir) return;

	pos += velocity;
	velocity -= g*dt;

	if(pos.y <= 0)
	{
		inAir = false;
		pos.y = 0;	//kdyby hrac propadl vrat ho nahoru
		velocity.y = 0;
	}
}

//jak se maj chovat kulky před teleportem a hranicí?
void Player::bulletMovement(double dt, const int POCETBOXU,  const int POCETPYRAMID, const int POCETPORTALU, Box* box[], Pyramid* pyramid[], const int world_size)
{
	/* samostatnej pohyb */
	for(it = shots.begin(); it != shots.end(); it++)
	{
		(*it)->move(world_size, dt);

//		if((*it)->move(world_size, dt))
//		{
//			it = shots.erase(it);
//		}
	}

	/* kolize střel s boxy */
	for (int i = 0; i < POCETBOXU; i++)
		for (it = shots.begin(); it != shots.end(); it++)
			if(areColliding(box[i]->getOBB(), (*it)->projectile->getOBS()))
			{
				/* znič střelu */
//				delete *it;
//				it = shots.erase(it);
//				it--;

				/* odrážej střely (k použití při nějaké vlajce */
				(*it)->shot_direct = glm::reflect((*it)->shot_direct, glm::normalize(collisionAxis(box[i]->getOBB(), (*it)->projectile->getOBS())));
			}

	/* kolize střel s pyramidami */
	for (int i = 0; i < POCETPYRAMID; i++)
		for (it = shots.begin(); it != shots.end(); it++)
			if(areColliding(pyramid[i]->getOBP(), (*it)->projectile->getOBS()))
			{
				/* znič střelu */
//				delete *it;
//				it = shots.erase(it);
//				it--;

				/* odrážej střely */
				(*it)->shot_direct = glm::reflect((*it)->shot_direct, glm::normalize(collisionAxis(pyramid[i]->getOBP(), (*it)->projectile->getOBS())));
			}

	/* pokud střela vyletí hodně vysoko -> znič střelu */
	for (it = shots.begin(); it != shots.end(); it++)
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

		if((dist.x*dist.x + dist.z*dist.z) < 36 && pos.y < portals[i]->scale.y)	//pythagorovka
		{
			float d1 = portals[i]->distance(pos);	//vzdalenost stredu tanku od primky tvorici portal
			float d2 = portals[i]->distance(pos + glm::vec3(speed_x, 0, speed_z));	//tank po framu
			if((d1 < 0 && d2 > 0) || (d1 > 0 && d2 < 0))	//jestli je tank po posunu za portalem (z obou stran)
			{

				pos = portals[i]->connectedPortal->position;
				tank_body->rotate(tank_body->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
				turret->rotate(turret->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
				tank_collision_box->rotate(tank_collision_box->yaw + (portals[i]->connectedPortal->yaw - portals[i]->yaw), 0, 0, 1);
			}
		}
	}
}
