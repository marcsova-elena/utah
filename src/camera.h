#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "utils.h"

class Camera
{
public:
	GLfloat cam_speed = 50;    //rychlost kamery
	GLfloat cam_runSpeed = 100;    //rychlost pri behu
	GLfloat sensitivity = 0.0025;   //sensitivita mysi
	glm::vec3 direction = {0, 0, -1};   //cil kam kamera miri
	glm::vec3 position;    //pozice kamery
	glm::vec3 up = {0, 1, 0};   //kde je nahore
	glm::mat4 view;
	glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 1000.0f);
private:
	GLdouble oldTime;   //cas od minuleho framu
	GLdouble dt;    //deltatime
	GLfloat speedSave;  //ulozeni rychlosti
	int width, height;
	bool w, s, a, d, shift, ctrl, space;

public:
	Camera(GLfloat x, GLfloat y, GLfloat z);

	void keyboardInput(GLFWwindow* window, int key, int action);    //input z klavesnice
	void mouseInput(GLFWwindow* window, double xpos, double ypos);  //input z mysi
	void cameraMatrices();  //matice spojene s kamerou, takze view a projection
	void cameraUpdate(double dt);


};

#endif // CAMERA_H


