#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "utils.h"

class Player;
class Camera
{
public:
	GLfloat cam_speed = 100/*100*/;    //rychlost kamery
	GLfloat cam_runSpeed = 20/*400*/;    //rychlost pri behu
	GLfloat sensitivity = 0.0025;   //sensitivita mysi	//0.0025
	glm::vec3 direction = {0, 0, -1};   //cil kam kamera miri
	glm::vec3 position;    //pozice kamery
	glm::vec3 up = {0, 1, 0};   //kde je nahore
	glm::mat4 view;
	glm::mat4 projection;
	bool freecam = true;
	int width, height;

private:
	GLdouble oldTime;   //cas od minuleho framu
	GLdouble dt;    //deltatime
	GLfloat speedSave;  //ulozeni rychlosti
	bool w, s, a, d, shift, ctrl, space;

public:
	Camera(GLfloat x, GLfloat y, GLfloat z);

	void keyboardInput(int key, int action);    //input z klavesnice
	void mouseInput(GLFWwindow* window, double mx, double my, double dt);  //input z mysi
	void cameraMatrices(const int w_width, const int w_height);  //matice spojene s kamerou, takze view a projection
	void cameraUpdate(double dt);
	void playerFollow(Player *tank, double camera_angle);
	virtual void resize(float width, float height);
};

#endif // CAMERA_H


/*
 * OVLADANI
	wsad pohyb, mysi rozhlizet se, shift sprint mode, ctrl dolu,
	space nahoru, v = smena camera modu (freecam/lock na tank)
*/
