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
#include "sphere.h"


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

Shader* pokusny_shader;
Shader* light_shader;
Box *box;
Box *lampa;
Sphere *pokus;

void init()
{
	pokusny_shader = new Shader("src/vertexProgram.vert","src/fragmentProgram.frag");
	light_shader = new Shader("src/vertexLight.vert", "src/fragmentLight.frag");

	/* Barva pozadí */
	glClearColor(0.515, 0.887, 0.961, 1); //barva nebe

    //glLineWidth(3);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    /* Zapneme Z-buffer */
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_DEPTH_TEST);
	box = new Box();
	lampa = new Box();
	lampa->setPosition(10.0, 10.0, 10.0);
	box->setScale(2);
	box->setColor(1.0, 0.0, 0.5);
	lampa->setColor(1.0, 1.0, 1.0);
    pokus = new Sphere;
}

float angle = 0;

void render(double dt)
{
	/*jak rychle se točí světlo */
	angle += 100*dt;

	/* Projekční matice promítne perspektivně na obrazovku, aby krychle blízko se zdála větší. */
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 1000.0f);

	cam.cameraMatrices();

	/* Aktivuji shader, pak teprve jde nastavovat jeho proměnné. */
	pokusny_shader->use();
	pokusny_shader->changeFloat(angle,"angle");
	pokusny_shader->changeMat4(lampa->getMatrix(), "model");
	pokusny_shader->changeMat4(cam.view,"view");
	pokusny_shader->changeMat4(projection,"projection");

	lampa->setPosition(10*sin(angle/35), 0, 10*cos(angle/35));
	lampa->draw();

	//box uprostred
	light_shader->use();

	light_shader->changeVec3(lampa->position, "light.position");	//light_shader->changeVec3(box->position, "light.position");
	light_shader->changeVec3({0.25, 0.25, 0.25}, "light.ambient");
	light_shader->changeVec3({0.4, 0.4, 0.4}, "light.diffuse");
	light_shader->changeVec3({0.5, 0.5, 0.5}, "light.specular");
	light_shader->changeFloat(32, "material.shininess");
	light_shader->changeVec3(cam.position, "viewPos");
	light_shader->changeVec3(glm::vec3(box->r, box->g, box->b), "material.diffuse");
	light_shader->changeVec3(glm::vec3(box->r, box->g, box->b), "material.ambient");
	light_shader->changeVec3(glm::vec3(box->r, box->g, box->b), "material.specular");
	light_shader->changeFloat(angle,"angle");
	light_shader->changeMat4(box->getMatrix(), "model");
	light_shader->changeMat4(cam.view,"view");
	light_shader->changeMat4(cam.projection,"projection");

    pokus->draw();
	box->draw();

    /* Zase deaktivuji, ať si ho omylem nepřepíši. */
    glUseProgram(0);
    glBindVertexArray(0);
}
int main()
{
	if(!createWindow(1280, 720, "Utah", true, true)) return -1;

    glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);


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
