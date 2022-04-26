#include "player.h"
#include "projectile.h"
#include "sat.h"

Player::Player()
{
	tank = new Group();
	turret = new Group();
	tank_head = new Box();
	tank_body = new Box();
	tank_barrel = new Box();
	tank_head->setPosition(0, 2.5, 0)->setScale(1.75, 1, 2);
	tank_body->setPosition(0, 0.75, 0)->setScale(3, 0.75, 4);
	tank_barrel->setPosition(0, 2.25, 5)->setScale(0.25, 0.25, 3);
	tank->add(tank_body);
	turret->add(tank_head);
	turret->add(tank_barrel);
	tank->add(turret);
	tank->setPosition(0, 0, 0);
	w = false, s = false, a = false, d = false;
}
Player::~Player()
{
	delete tank;
}
void Player::draw(Shader* shader, Camera* cam)
{
	tank->draw(shader, cam);

	for(auto s = shots.begin(); s != shots.end(); s++)
	{
		if((*s)->draw(shader,cam)){ //vrati true, kdyz strela vyletne mimo svet
			s = shots.erase(s);
		}
	}
}
void Player::movement(double dt, Camera *followingCam, const int POCETBOXU, Box* box[])
{
	/* wsad movement */
<<<<<<< HEAD
	if(w) pos.z += speed*dt;
	if(s) pos.z -= speed*dt;
	if(a) pos.x += speed*dt;
	if(d) pos.x -= speed*dt;
=======
	double speed_x = speed*dt*sin(glm::radians(tank_body->yaw));
	double speed_y = speed*dt*cos(glm::radians(tank_body->yaw));

	if(w){
		pos.x += speed_x;
		pos.z += speed_y;
	}
	if(s){
		pos.x -= speed_x;
		pos.z -= speed_y;
	}

	static const float side_speed = 0.4;
	speed_x *=-1;

	if(a && (w ^ s)){
		pos.x += speed_y*side_speed;
		pos.z += speed_x*side_speed;
	}
	if(d && (w ^ s)){
		pos.x -= speed_y*side_speed;
		pos.z -= speed_x*side_speed;
	}
>>>>>>> a3c435716c6cb775786ebff691ef6c3956fa5bcb

	jump(dt);
	tank->setPosition(pos);

	/* kolize */
	for(int i = 0;i < POCETBOXU;i++)
		if(areColliding(box[i]->getOBB(true), tank_body->getOBB(true)))
		{
			pos += collisionAxis(box[i]->getOBB(true), tank_body->getOBB(true));
		}

	//follow_turret();
	tank->setPosition(pos);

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

	if(key == GLFW_KEY_SPACE && action == GLFW_PRESS){
		if(!jmp){
			jmp = true;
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
	mx = (mx - width) * turret_speed;  //pohnuti od stredu obrazovky
	turret->rotate(0, 0, mx);
	followingCam->playerFollow(this);
}

void Player::mouseClick(GLFWwindow * window, int button, int action, int mods){
	if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE){

		glm::vec3 shift = {0, tank_barrel->position.y, 0};
		shots.push_back(new Projectile({
											sin(glm::radians(turret->yaw)),
											0,
											cos(glm::radians(turret->yaw))
									   },
											tank->position + shift)); //pozor: globalni pozice shapu v groupe se nemeni. je to chyba, nebo vlastnost?
	}
}

void Player::jump(double dt){
	static const glm::vec3 g = {0,5,0};

	if(!jmp) return;

	if(velocity.y == 0) jmp = false;

	pos += velocity;
	velocity -= g*dt;

	if(pos.y < 0){
		jmp = false;
		pos.y = 0;
	}
}

void Player::follow_turret(){
	static const glm::vec3 g = {0,0.05,0};

	float ty = int(turret->yaw)%360;
	float by = int(tank_body->yaw)%360;


	double rot = ty - by;

	if(abs(rot) > 1)
		rot = 1 * (ty - by < 0? -1:1);


	//tank_body->deltaRotate(0,0,rot);
}

