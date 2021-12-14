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

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

Camera cam;
Box *box;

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
	/*if(key == GLFW_KEY_W && action == GLFW_PRESS)
	{

	}*/
}

void glfw_mouse_click_callback(GLFWwindow * window, int button, int action, int mods)
{

}

void glfw_mouse_move_callback(GLFWwindow * window, double xpos, double ypos)
{

}

bool createWindow(int width, int height, string title, bool vsync, bool core = true)
{
	if (glfw_window) return false;
	if (!glfwInit()) return false;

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

void init()
{
	pokusny_shader = new Shader("src/vertexProgram.vert","src/fragmentProgram.frag");


	/* Barva pozadí */
	glClearColor(0.1, 0.1, 0.15, 1);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	makeFrustum(45, 1280.0 / 720.0, 0.1, 1000.0);

    /* Zapneme Z-buffer */
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_DEPTH_TEST);
	box = new Box(10.0, 10.0, 10.0, 0.99, 0.08, 0.35);

	/* Nekreslíme zadní stěny, přední má vrcholy v pořadí proti směru hodinových ručiček */
	/*glFrontFace(GL_CCW);
	glCullFace(GL_BACK);
	//glEnable(GL_CULL_FACE);*/
}

float angle = 0;
unsigned int angle_location;

void render(double dt)
{
	angle += 90*dt;

	glm::mat4 model = glm::mat4();
	model = glm::translate(model, glm::vec3(0, 0, -10));
	model = glm::rotate(model, glm::radians(float(angle)), glm::vec3(-1, 1, -1));
	/* Projekční matice promítne perspektivně na obrazovku, aby krychle blízko se zdála větší. */
	glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 20.0f);

	cam.move();

	/* Aktivuji shader, pak teprve jde nastavovat jeho proměnné. */
	pokusny_shader->use();

	pokusny_shader->changeFloat(angle,"angle");
	pokusny_shader->changeMat4(box->getMatrix(), "model");
	pokusny_shader->changeMat4(cam.view,"view");
	pokusny_shader->changeMat4(projection,"projection");

	//pokusny_shader->changeVec(glm::vec3(1, 2, 3), "pos");
	//pokusny_shader->changeVec(1, 2, 3, "pos");

	box->rotate(angle, true, false, false);
	/* Spustím kreslení. */
	box->draw();
    /* Zase deaktivuji, ať si ho omylem nepřepíši. */
    glUseProgram(0);
    glBindVertexArray(0);

}
int main()
{
	if(!createWindow(1280, 720, "OpenGL", true, true)) return -1;

	init();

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

