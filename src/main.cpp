#include <iostream>			//old main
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

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

Camera cam(0, 0, 5);
Box *box;
Box *slunce;

Box *arena; //místo tohohle bude quad
Pyramid *pyramid;

bool pause = false;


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
	if(key == GLFW_KEY_Q && action == GLFW_PRESS)
	{
			if(pause)
					pause = false;
			else
					pause = true;
		//pause ? !pause : pause;
	}
	/*if(key == GLFW_KEY_W && action == GLFW_PRESS)
	{

	}*/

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

	/* antialiasing - zahlazování okrajů -> rozdělení pixelu na 4 */
	glfwWindowHint(GLFW_SAMPLES, 4);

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

Shader* pokusny_shader;
Shader* lightShade;

void init()
{
	pokusny_shader = new Shader("src/vertexProgram.vert","src/fragmentProgram.frag");
	lightShade = new Shader("src/shading.vert","src/shading.frag");

	/* Barva pozadí */
//	glClearColor(0.1, 0.1, 0.15, 1); //tmavá
//	glClearColor(0.532, 0.572, 0.99, 1); //světle fialová
	glClearColor(0.515, 0.887, 0.961, 1); //barva nebe

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	makeFrustum(45, 1280.0 / 720.0, 0.1, 1000.0);

	/* Zapneme Z-buffer */
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);


	box = new Box(0.0, 2.0, 0.0, 1.0, 0.0, 1.0);
	box->scale(2);
	slunce = new Box(10.0, 10.0, 10.0, 0.0, 0.0, 0.0);
	slunce->scale(0.25);

	pyramid->position = {5.0, 1.0, 5.0};
	pyramid = new Pyramid(pyramid->position);
	//pyramid->scale(5);

	arena = new Box(0.0, -1.0, 2 * 2.0, 0.784, 0.8, 0.431);
	arena->scale(10, 1, 10);

}

float angle = 0;
unsigned int angle_location;

void render(double dt)
{
	/*jak rychle se točí světlo */
	if(!pause) angle += 2*dt;

	/* Projekční matice promítne perspektivně na obrazovku, aby krychle blízko se zdála větší. */
	glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 20.0f);

	cam.cameraMatrices();

	/* Aktivuji shader, pak teprve jde nastavovat jeho proměnné. */

	/*slunce */
	pokusny_shader->use();
	pokusny_shader->changeFloat(angle,"angle");
	pokusny_shader->changeMat4(slunce->getMatrix(), "model");
	pokusny_shader->changeMat4(cam.view,"view");
	pokusny_shader->changeMat4(projection,"projection");

	 slunce->position(5 * sin(angle), 2 * cos(angle), 5 * cos(angle));
	//slunce->rotate(angle, false, true, false);
	slunce->draw();

	/*kreslení objektu*/
	lightShade->use();
	lightShade->changeFloat(angle,"angle");
	lightShade->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	lightShade->changeVec3({0, 0.5, 0.5},"material.ambient");
	lightShade->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	lightShade->changeVec3({0, 0.5, 0.5},"material.diffuse");
	lightShade->changeVec3({1, 1, 1},"light.specular");
	lightShade->changeVec3({0, 0.95, 0.95},"material.specular");
	lightShade->changeVec3({slunce->x, slunce->y, slunce->z},"light.position");
	lightShade->changeVec3(cam.position,"viewPos");
	lightShade->changeMat4(box->getMatrix(), "model");


	lightShade->changeMat4(cam.view,"view");
	lightShade->changeMat4(projection,"projection");

	box->draw();

	/* arena */
	//lightShade->use();
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.specular");
	lightShade->changeMat4(arena->getMatrix(), "model");
	arena->draw();

	/*  pyramida */
	lightShade->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	lightShade->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	lightShade->changeVec3({0.937, 0.729, 0.035},"material.specular");
	lightShade->changeMat4(pyramid->getMatrix(), "model");
	pyramid->draw();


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
