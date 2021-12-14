#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <math.h>

#include "utils.h"
#include "camera.h"

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

Camera cam(0, 0, 5);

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

unsigned int shader_program;
/* Vytvoříme VAO objekt sdružující buffery a konfiguraci atributů. */
GLuint vertex_array_object;
/* Modelová matice umístí objekt ze svých lokálních souřadnic s nulou uprostřed do světa. */

void init()
{

    static const char * vertex_shader_source = R"###(
        #version 120

        attribute vec3 pos_in;
        attribute vec3 color_in;
        attribute vec2 uv_in;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        varying vec3 color;
        varying vec2 uv;

        void main()
        {
            gl_Position = projection * view * model * vec4(pos_in, 1);
            color = color_in;
            uv = uv_in;
        }
    )###";

    static const char * fragment_shader_source = R"###(
        #version 120

        varying vec3 color;
        varying vec2 uv;

        uniform float angle;

        void main()
        {
            float dist_from_center = length(vec2(0.5, 0.5) - uv) / (sqrt(2) * 0.5);
            float wave_coef = sin(dist_from_center * 6.28 * 10 + angle / 360.0 * 6.28 * 4) / 2.0 + 0.5;
            wave_coef *= wave_coef;

            gl_FragColor = vec4(color * wave_coef + (1.0 - color) * (1.0 - wave_coef), 1);
        }
    )###";



    // load and compile shaders
    int res;

    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_shader_source, NULL);
    glCompileShader(vertex_shader);

    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &res);
    if(res == 0)
    {
        int len;
        char msg[1024];
        glGetShaderInfoLog(vertex_shader, 1024, &len, msg);

        cout << "Shader compilation error:" << endl;
        cout << msg << endl;
    }

    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_source, NULL);
    glCompileShader(fragment_shader);

    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &res);
    if(res == 0)
    {
        int len;
        char msg[1024];
        glGetShaderInfoLog(fragment_shader, 1024, &len, msg);

        cout << "Shader compilation error:" << endl;
        cout << msg << endl;
    }

    shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    glGetProgramiv(shader_program, GL_LINK_STATUS, &res);
    if(res == 0)
    {
        int len;
        char msg[1024];
        glGetProgramInfoLog(shader_program, 1024, &len, msg);

        cout << "Shader linking error:" << endl;
        cout << msg << endl;
    }

    glValidateProgram(shader_program);
    glGetProgramiv(shader_program, GL_LINK_STATUS, &res);

    if(res == 0)
    {
        int len;
        char msg[1024];
        glGetProgramInfoLog(shader_program, 1024, &len, msg);

        cout << "Shader validation error:" << endl;
        cout << msg << endl;
    }

    glGenVertexArrays(1, &vertex_array_object);

    /* Následující příkazy budou pracovat s tímto objektem. */
    glBindVertexArray(vertex_array_object);

    GLfloat vertex_array[] =
    {
        // position     color       UV
        //predni
        -1, -1, 1,      1, 1, 1,    0, 0,
        1, -1, 1,       1, 1, 1,    0, 1,
        1, 1, 1,        1, 1, 1,    1, 1,
        -1, 1, 1,       1, 1, 1,    1, 0,

        //zadni
        1, -1, -1,      0, 1, 0,    0, 0,
        -1, -1, -1,     0, 1, 0,    0, 1,
        -1, 1, -1,      0, 1, 0,    1, 1,
        1, 1, -1,       0, 1, 0,    1, 0,

        //prava stena
        1, -1, 1,       1, 0, 0,    0, 0,
        1, -1, -1,      1, 0, 0,    0, 1,
        1, 1, -1,       1, 0, 0,    1, 1,
        1, 1, 1,        1, 0, 0,    1, 0,

        //leva stena
        -1, -1, -1,     0, 0, 1,    0, 0,
        -1, -1, 1,      0, 0, 1,    0, 1,
        -1, 1,  1,      0, 0, 1,    1, 1,
        -1, 1, -1,      0, 0, 1,    1, 0,

        // horni - Green
        -1, 1,  1,      0, 1, 0,    0, 0,
        -1, 1, -1,      0, 1, 0,    0, 1,
         1, 1, -1,      0, 1, 0,    1, 1,
         1, 1,  1,      0, 1, 0,    1, 0,

        //spodni stena
        -1, -1, -1,     0, 1, 1,    0, 0,
        1, -1, -1,      0, 1, 1,    0, 1,
        1, -1, 1,       0, 1, 1,    1, 1,
        -1, -1, 1,      0, 1, 1,    1, 0

    };

    /* Vytvoříme vertex buffer pro data vrcholů. */
    GLuint vertex_buffer_object;
    glGenBuffers(1, &vertex_buffer_object);

    /* Následující příkazy budou pracovat s tímto bufferem. */
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object);

    /* Nahrajeme data do paměti grafické karty, v programu pak mohou zaniknout. */
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex_array), vertex_array, GL_STATIC_DRAW);
    //std::cout << sizeof(vertex_array) << std::endl;

    GLint index_array[] =
    {
            //predni stena
            0, 1, 2,  0, 2, 3,
            //zadni stena
            4, 5, 6,  4, 6, 7,
            //prava stena
            8, 9, 10,  8, 10, 11,
            //leva stena
            12, 13, 14, 12, 14, 15,
            //horni stena
            16, 17, 18, 16, 18, 19,
            //spodni stena
            20, 21, 22, 20, 22, 23
    };

    /* Vytvoříme element buffer pro pole indexů. */
    GLuint element_buffer_object;
    glGenBuffers(1, &element_buffer_object);

    /* Následující příkazy budou pracovat s tímto bufferem. */
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer_object);

    /* Nahrajeme data do paměti grafické karty, v programu pak mohou zaniknout. */
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(index_array), index_array, GL_STATIC_DRAW);

    /* Atribut č. 0 = pozice */
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,                                  // Číslo atributu dle shaderu
        3,                                  // Počet hodnot
        GL_FLOAT,                           // Typ proměnné
        GL_FALSE,                           // Normalizováno?
        8 * sizeof(GLfloat),                // Střída
        (void*)0                            // Posun od začátku bufferu
    );

    /* Atribut č. 1 = barva */
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,                                  // Číslo atributu dle shaderu
        3,                                  // Počet hodnot
        GL_FLOAT,                           // Typ proměnné
        GL_FALSE,                           // Normalizováno?
        8 * sizeof(GLfloat),                // Střída
        (void*)(3 * sizeof(float))          // Posun od začátku bufferu
    );

    /* Atribut č. 2 = UV souřadice */
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,                                  // Číslo atributu dle shaderu
        2,                                  // Počet hodnot
        GL_FLOAT,                           // Typ proměnné
        GL_FALSE,                           // Normalizováno?
        8 * sizeof(GLfloat),                // stride
        (void*)(6 * sizeof(float))          // Posun od začátku bufferu
    );


	/* Barva pozadí */
    glClearColor(0.1, 0.1, 0.15, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    makeFrustum(45, 1280.0 / 720.0, 0.1, 1000.0);

    /* Zapneme Z-buffer */
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_DEPTH_TEST);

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

	cam.cameraMatrices();

    /* Aktivuji VAO i se všemi buffery a konfigurací atributů. */
    glBindVertexArray(vertex_array_object);

    /* Aktivuji shader, pak teprve jde nastavovat jeho proměnné. */
    glUseProgram(shader_program);
    GLint loc = glGetUniformLocation(shader_program, "model");
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(model));
    GLint voc = glGetUniformLocation(shader_program, "view");
    glUniformMatrix4fv(voc, 1, GL_FALSE, glm::value_ptr(cam.view));
    GLint poc = glGetUniformLocation(shader_program, "projection");
    glUniformMatrix4fv(poc, 1, GL_FALSE, glm::value_ptr(projection));

    glUniform1f(angle_location, angle);

    /* Spustím kreslení. */
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    /* Zase deaktivuji, ať si ho omylem nepřepíši. */
    glUseProgram(0);
    glBindVertexArray(0);

}
int main()
{
    if(!createWindow(1280, 720, "OpenGL", true, true)) return -1;
	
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

