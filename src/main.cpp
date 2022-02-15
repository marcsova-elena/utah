#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <math.h>

#include "utils.h"
#include "camera.h"
#include "box.h"
#include "shader.h"
#include "pyramid.h"
#include "group.h"
#include "texture.h"

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

Camera cam(-5, 5, -5);	//cam(0, 0, 5)

void glfw_error_callback(int error, const char * description)
{
	cout << "GLFW error " << error << ": " << description << endl;
}

void glfw_key_callback(GLFWwindow * window, int key, int scancode, int action, int mods)
{
	if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
	{
		keep_running = false;
	}
	cam.keyboardInput(window, key, action);
}

void glfw_mouse_click_callback(GLFWwindow * window, int button, int action, int mods)
{

}

void glfw_mouse_move_callback(GLFWwindow * window, double xpos, double ypos)
{
		cam.mouseInput(window, xpos, ypos);
}

bool createWindow(int width, int height, string title, bool vsync, bool core = true)
{
	if (glfw_window) return false;
	if (!glfwInit()) return false;

	glfwWindowHint(GLFW_SAMPLES, 4);	//antialiasing x4

	glfwSetErrorCallback(glfw_error_callback);


	if(core)
	{
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	}

	// create window using GLFW
	if (!(glfw_window = glfwCreateWindow(width, height, title.c_str(), NULL, NULL)))
	{
		glfwTerminate();
		return false;
	}

	cout << "GLFW " << glfwGetVersionString() << endl;

	glfwSetKeyCallback(glfw_window, glfw_key_callback);
	glfwSetMouseButtonCallback(glfw_window, glfw_mouse_click_callback);
	glfwSetCursorPosCallback(glfw_window, glfw_mouse_move_callback);

	glfwMakeContextCurrent(glfw_window);

	if (vsync) glfwSwapInterval(1); // <-- VSYNC on

	cout << "OpenGL version: " << glGetString(GL_VERSION) << endl;
	cout << "Renderer: " << glGetString(GL_RENDERER) << endl;
	cout << "Vendor: " << glGetString(GL_VENDOR) << endl;
	cout << "Shading language: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << endl;

	// load OpenGL functions using GLEW
	if (glewInit() != GLEW_OK)
	{
		glfwDestroyWindow(glfw_window);
		glfw_window = NULL;
		glfwTerminate();
	}

	cout << "GLEW" << endl;

	return true;
}

/* Vytvoříme VAO objekt sdružující buffery a konfiguraci atributů. */

//shadery
Shader* pokusny_shader;
Shader* light_shader;
//tank
Group* tank;
Group* turret;
Box* tank_head;
Box* tank_body;
Box* tank_cannon;
//osvetleni
Box *lampa;
//textury
Texture* texture;

void init()
{
	//shadery
	pokusny_shader = new Shader("src/vertexProgram.vert","src/fragmentProgram.frag");
	light_shader = new Shader("src/vertexLight.vert", "src/fragmentLight.frag");

	/* Barva pozadí */
	glClearColor(0.515, 0.887, 0.961, 1); //barva nebe

    /* Zapneme Z-buffer */
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_DEPTH_TEST);

	lampa = new Box();
	lampa->setPosition(10.0, 10.0, 10.0);
	lampa->setColor(1.0, 1.0, 1.0);

	texture = new Texture("idk lol");

	//tank
	tank = new Group();
	turret = new Group();
	tank_head = new Box();
	tank_body = new Box();
	tank_cannon = new Box();
	tank_head->setColor(0.8, 1, 0.8);
	tank_head->setPosition(0, 2.5, 0);
	tank_head->setScale(1.75, 1, 2);
	tank_body->setColor(0.8, 1, 0.8);
	tank_body->setPosition(0, 0, 0);
	tank_body->setScale(3, 1.5, 4);
	tank_cannon->setColor(0.8, 1, 0.8);
	tank_cannon->setPosition(0, 2.25, 5);
	tank_cannon->setScale(0.25, 0.25, 3);
	tank->add(tank_body);
	turret->add(tank_head);
	turret->add(tank_cannon);
	tank->add(turret);
}

float angle = 0;

void render(double dt)
{
	/*jak rychle se točí světlo */
	angle += 100*dt;

	cam.cameraMatrices();

	/* Aktivuji shader, pak teprve jde nastavovat jeho proměnné. */
	pokusny_shader->use();
	pokusny_shader->changeFloat(angle,"angle");
	pokusny_shader->changeMat4(lampa->getMatrix(), "model");
	pokusny_shader->changeMat4(cam.view,"view");
	pokusny_shader->changeMat4(cam.projection,"projection");

	lampa->setPosition(10*sin(angle/35), 0, 10*cos(angle/35));	//pohyb svetla
	lampa->draw();

	//kresleni tanku
	light_shader->use();

	light_shader->changeVec3(lampa->position, "light.position");	//light_shader->changeVec3(box->position, "light.position");
	light_shader->changeVec3({0.25, 0.25, 0.25}, "light.ambient");
	light_shader->changeVec3({0.4, 0.4, 0.4}, "light.diffuse");
	light_shader->changeVec3({0.1, 0.1, 0.1}, "light.specular");
	light_shader->changeFloat(32, "material.shininess");	//32
	light_shader->changeVec3(cam.position, "viewPos");
	light_shader->changeFloat(angle,"angle");
	light_shader->changeMat4(cam.view,"view");
	light_shader->changeMat4(cam.projection,"projection");

	//tank->draw(light_shader);	//varovani - nezapinat

	tank->setPosition(10*sin(angle/35), 0, 10*cos(angle/35));

    /* Zase deaktivuji, ať si ho omylem nepřepíši. */
    glUseProgram(0);
    glBindVertexArray(0);
}
int main()
{
	if(!createWindow(1280, 720, "Utah", true, true)) return -1;

	init();

	glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	/* Hlavní smyčka */
	double delta = 0;
	double old_time = glfwGetTime();
	double total_time = 0;
	int ticks = 0;
	double max_delta = 0;
	while (keep_running && !glfwWindowShouldClose(glfw_window))
	{
		// process input
		glfwPollEvents();

		// render frame
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		render(delta);
		glfwSwapBuffers(glfw_window);

		// measure how long it took
		double new_time = glfwGetTime();
		delta = new_time - old_time;
		old_time = new_time;

		ticks++;
		total_time += delta;

		if(delta > max_delta)
			max_delta = delta;

		//camera update
		cam.cameraUpdate(delta);

		// write out FPS
		if(total_time > 3.0)
		{
			double fps = ticks / total_time;
			cout << "FPS: " << fps << " (" << (total_time / ticks * 1000) << " ms), max " << (max_delta * 1000) << " ms" << endl;

			total_time = 0;
			ticks = 0;
			max_delta = 0;
		}
	}


	glfwDestroyWindow(glfw_window);

	glfw_window = NULL;

	glfwTerminate();

	cout << "Finished." << endl;
	return 0;
}

//todo : v kamere v projection matrixu je fixed window size
//		: destruktovat shadery a kryhlicky
//zhezcit shape classu
