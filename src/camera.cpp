#include "camera.h"
#include <stdio.h>
#include "player.h"

Camera::Camera(GLfloat x, GLfloat y, GLfloat z)
{
	position = {x, y, z};
	oldTime = glfwGetTime();
	w = false, s = false, a = false, d = false;
	shift = false, space = false, ctrl = false;
	speedSave = cam_speed;

	w = false, s = false, a = false, d = false;
}
void Camera::cameraUpdate(double dt)
{
	//wsad - pohyb
	if(w) position += direction*cam_speed*dt;
	if(s) position -= direction*cam_speed*dt;
	if(a) position -= glm::normalize(glm::cross(direction, up)) * cam_speed*dt;
	if(d) position += glm::normalize(glm::cross(direction, up)) * cam_speed*dt;

	//rychlovani shiftem
	if(shift)
	{
		cam_speed = cam_runSpeed;
	}
	else	//(!shift)
	{
		cam_speed = speedSave;
	}

	//nahoru a dolu spacem a ctrl
	if(space)
	{
		position += up*cam_speed*dt;
	}
	if(ctrl)
	{
		position -= up*cam_speed*dt;
	}
}
void Camera::keyboardInput(int key, int action)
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

	//rychlovani shiftem
	if(key == GLFW_KEY_LEFT_SHIFT && action == GLFW_PRESS) shift = true;
	if(key == GLFW_KEY_LEFT_SHIFT && action == GLFW_RELEASE) shift = false;

	//nahoru a dolu spacem a ctrl
	if(key == GLFW_KEY_SPACE && action == GLFW_PRESS) space = true;
	if(key == GLFW_KEY_SPACE && action == GLFW_RELEASE) space = false;

	if(key == GLFW_KEY_LEFT_CONTROL && action == GLFW_PRESS) ctrl = true;
	if(key == GLFW_KEY_LEFT_CONTROL && action == GLFW_RELEASE) ctrl = false;
}
void Camera::mouseInput(GLFWwindow* window, double mx, double my, double dt)
{
	int w_width, w_height;
	glfwGetWindowSize(window, &w_width, &w_height);

	my = -my;
	mx = (mx - w_width) * sensitivity;  //da se od stredu obrazovky
	my = (my - w_height) * sensitivity;

	//limitace otoceni kamery nahoru, aby se ti nazatocila hlava
	if(my >= 1.45) my = 1.45;
	if(my <= -1.45) my = -1.45;

	direction = {cos(mx)*cos(my), sin(my), sin(mx)*cos(my)};    //kalkulace toho, kam se kamera kouka podle mysi
}
void Camera::cameraMatrices(const int w_width, const int w_height)
{
	view = glm::lookAt(position, position + direction, up);
	projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 1375.0f);
}

void Camera::playerFollow(Player *tank, double camera_angle)
{
	if(tank->blenderTank)
	{
		glm::vec3 shift = {0,tank->tank_bodyB->scale.y + tank->tank_headB->scale.y + 3,0};
		glm::vec3 lookat = {sin(glm::radians(tank->turretB->yaw)), camera_angle, cos(glm::radians(tank->turretB->yaw))};

		position = tank->pos + shift - 10 * lookat;
		direction = {lookat}; //(tank->tank_barrel->position - tank->tank_head->position)}; // + smer strely
	}
	else
	{
		glm::vec3 shift = {0,tank->tank_body->scale.y + tank->tank_head->scale.y + 3,0};
		glm::vec3 lookat = {sin(glm::radians(tank->turret->yaw)), camera_angle, cos(glm::radians(tank->turret->yaw))};

		position = tank->pos + shift - 10 * lookat;
		direction = {lookat}; //(tank->tank_barrel->position - tank->tank_head->position)}; // + smer strely
	}
}

void Camera::resize(float width, float height)
{
	projection = glm::perspective(glm::radians(45.0f), width / height, 0.1f, 1375.0f);
	this->width = width;
	this->height = height;
}
