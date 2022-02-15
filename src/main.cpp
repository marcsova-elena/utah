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
#include "sphere.h"
#include "world.h"
#include "texture.h"

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

Camera cam(-5, 5, -5);	//cam(0, 0, 5)
float angle = 0;
World *world;
Texture* textura;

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
Sphere *pokus;

void init()
{
	/* Background color */
	glClearColor(0.515, 0.887, 0.961, 1); //sky blue

    //glLineWidth(3);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    /* Zapneme Z-buffer */
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_DEPTH_TEST);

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

	pokus = new Sphere;
	world = new World();
}

void render(double dt)
{
	/* Projekční matice promítne perspektivně na obrazovku, aby krychle blízko se zdála větší. */
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 1000.0f);

	angle += 2 * dt; // jak rychle se točí světlo
	world->draw(angle, &cam, projection); //kresli celej svět
	cam.cameraMatrices();

	/* Zase deaktivuji, ať si ho omylem nepřepíši. */
	glUseProgram(0);
	glBindVertexArray(0);
}

int main()
{
	if(!createWindow(1280, 720, "Utah", true, true)) return -1;

    glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);


	init();

	glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //grabnutí kurzoru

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
