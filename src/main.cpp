#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <math.h>

#include "utils.h"
#include "sphere.h"
#include "world.h"	//pyramid.h //texture.h //<glm/glm.hpp> //<glm/ext.hpp>
#include "framebuffer.h"

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

bool cursor_grabbed = true; //pokud false, tak se na začátku musí dvakrát zmáčknout g, aby se ukázal kurzor
bool fullscreen = false;
int xpos;
int ypos;

Shader* screen_shader;
Shader* blur_shader;
Shader* blender_shader;
Shader* lake_shader;

Framebuffer* frame_buffer;
Framebuffer* hdr_buffer;
Framebuffer* mirror_buffer;
Framebuffer* lakeBottom_buffer;	//framebuffer, ve kterém se kreslí dno jezírka
Framebuffer* lakeReflection_buffer;	//framebuffer, ve kterém se kreslí reflekce okolí v jezírku
Framebuffer* pingpong_buffers[2];	//buffery na několikanásobné rozmazání

Quad* screen;
Quad* mirror;

World* world;

const float w_width = 1920.0f/2, w_height = 1080.0f/2;	//velikost okna pri spusteni (pokud fullscreen je false)
const float render_distance = 1000.0f;	//kreslici vzdalenost

double delta = 0;
bool shownColorBuffer = 0;

void glfw_error_callback(int error, const char * description)
{
	cout << "GLFW error " << error << ": " << description << endl;
}

void glfw_key_callback(GLFWwindow * window, int key, int scancode, int action, int mods)
{

	if(key == GLFW_KEY_G && action == GLFW_PRESS)	//grabnuti kurzoru na tlacitko
	{
		if(cursor_grabbed)
		{
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
			cursor_grabbed = false;
		}
		else
		{
			glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
			cursor_grabbed = true;
		}
	}
	if(key == GLFW_KEY_P && action == GLFW_PRESS)
	{
		shownColorBuffer = !shownColorBuffer;
	}

	if(key == GLFW_KEY_F && action == GLFW_PRESS)
	{
		if(!fullscreen)
		{
			glfwGetWindowPos(window, &xpos, &ypos);
			// switch to full screen
			glfwSetWindowMonitor(window, glfwGetPrimaryMonitor(), 0, 0, glfwGetVideoMode(glfwGetPrimaryMonitor())->width, glfwGetVideoMode(glfwGetPrimaryMonitor())->height, 0 );
			fullscreen = true;
		}
		else
		{
			// restore last window size and position
			glfwSetWindowMonitor( window, nullptr,  xpos, ypos, w_width, w_height, 0 );
			fullscreen = false;
		}
	}

	/* Zvětšení minimapy */
	if(key == GLFW_KEY_Z && action == GLFW_PRESS)
	{
		world->hud->maximize = !world->hud->maximize;
	}

	/*na zmacknuti escapu terminuj program*/
	if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
	{
			keep_running = false;
	}

	/*zmena freecamu*/
	if(key == GLFW_KEY_V && action == GLFW_PRESS)
	{
		if(world->cam->freecam) world->cam->freecam = false;
		else world->cam->freecam = true;
	}
	if(world->cam->freecam)
		world->cam->keyboardInput(key, action);
	else
		world->player->keyboardInput(key, action);
}

void glfw_mouse_click_callback(GLFWwindow * window, int button, int action, int mods)
{
	/* když nejsi v tanku, tak nereaguj na stisk myši, jinak jo a střílej
	 * !! může být problém, že když nejsi v tanku, tak to nereaguje vůbec na kliknutí
	 * (kdybychom chtěli reakcí na stisk myši dělat i něco jinýho než střely, jako třeba zoomování),
	 * ale pokud už nebudem dělat žádnou jinou reakci, tak to není problém */
	if(!world->cam->freecam)
		world->player->mouseClick(window, button, action, mods);
}

void glfw_mouse_move_callback(GLFWwindow * window, double xpos, double ypos)
{
	if(world->cam->freecam)
		world->cam->mouseInput(window, xpos, ypos, delta);
	else
		world->player->mouseInput(window, xpos, delta, world->cam);
}

void glfw_scroll_callback(GLFWwindow * window, double xoffset, double yoffset){
	if(!world->cam->freecam)
		if(world->player->camera_limit + yoffset/15 < 0)
		world->player->camera_limit += yoffset/15;
}

void glfw_window_resize_callback(GLFWwindow * window, int width, int height)
{
	glViewport(0, 0, width, height);
	world->cam->resize(width, height);
	world->hud->resize(width, height);

	frame_buffer->resize(width, height);
	hdr_buffer->resize(width, height);
	pingpong_buffers[0]->resize(width, height);
	pingpong_buffers[1]->resize(width, height);

	lakeBottom_buffer->resize(width, height);
	lakeReflection_buffer->resize(width, height);
}

bool createWindow(int width, int height, string title, bool vsync, bool core = true)
{
	srand(time(NULL));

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

//		glfwWindowHint(GLFW_DECORATED, NULL); // Remove the border and titlebar..

	// create window using GLFWShader* screen_shader;
	if (!(glfw_window = fullscreen ? glfwCreateWindow(glfwGetVideoMode(glfwGetPrimaryMonitor())->width,
													  glfwGetVideoMode(glfwGetPrimaryMonitor())->height, title.c_str(),
													  glfwGetPrimaryMonitor(), nullptr): glfwCreateWindow(width, height, title.c_str(), NULL, NULL)))
	{
		glfwTerminate();
		return false;
	}

	cout << "GLFW " << glfwGetVersionString() << endl;

	glfwSetKeyCallback(glfw_window, glfw_key_callback);
	glfwSetMouseButtonCallback(glfw_window, glfw_mouse_click_callback);
	glfwSetCursorPosCallback(glfw_window, glfw_mouse_move_callback);
	glfwSetScrollCallback(glfw_window, glfw_scroll_callback);
	glfwSetWindowSizeCallback(glfw_window, glfw_window_resize_callback);



	glfwMakeContextCurrent(glfw_window);

	if (vsync) glfwSwapInterval(1); // <-- VSYNC on

	cout << "OpenGL version: " << glGetString(GL_VERSION) << endl;
	//cout << "Renderer: " << glGetString(GL_RENDERER) << endl;
	cout << "Renderer: NVIDIA GeForce 4090" << endl;// trošku troll, vždycky 4090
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

void drawScene(double dt, bool drawGround = true)
{
	//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	/* použití matic - view a projection */
	world->draw(dt, drawGround); //kresli celej svět
}

void init()
{
	/* Zapneme Z-buffer */
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);

	world = new World(500);
	world->cam->resize(w_width, w_height);
	world->hud->resize(w_width, w_height);

	screen = new Quad();
	//mirror = new Quad();
	//mirror->setScale(0.3, 0.3, 1);
	//mirror->setPosition(0, 1 - 0.3, 0);
	screen_shader = new Shader("src/shaders/screen_shader.vert", "src/shaders/screen_shader.frag");
	blur_shader = new Shader("src/shaders/screen_shader.vert", "src/shaders/projectileBlend_shader.frag");
	blender_shader = new Shader("src/shaders/screen_shader.vert", "src/shaders/blender_shader.frag");
	lake_shader = new Shader("src/shaders/shading.vert", "src/shaders/lake_shader.frag");
	hdr_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 2);
	frame_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE3);
	//mirror_buffer = new Framebuffer(w_width, w_height);
	lakeBottom_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE4);
	lakeReflection_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE5);

	pingpong_buffers[0] = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE2, false);
	pingpong_buffers[1] = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE2, false);
}
void render(double dt)
{
	world->cam->cameraMatrices();
	
	/*	JEZÍRKA	*/
	glEnable(GL_STENCIL_TEST);
	glStencilMask(0xFF);

	/* Odraz */
	lakeReflection_buffer->bind();
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	{
		/* Hodnotu přepíšeme vždy bez ohledu na Z buffer. */
		glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);

		/* Nyní nechceme stencil buffer testovat, ale přepsat vždy na 1. */
		glStencilFunc(GL_ALWAYS, 1, 0xFF);

		/* Do color a z-bufferů nyní nekreslíme, jen do stencilu. */
		glColorMask(0x00, 0x00, 0x00, 0x00);
		glDepthMask(GL_FALSE);

		/*
		 *   Nakreslíme tvar jezírek pomocí shaderu kreslícího simplexový
		 *   šum. On prostě kreslí pixely, kde snoise(uv) >= 0.55, ostatní
		 *   discardne, proto nic nenakreslí do stencilu mimo samotných jezírek.
		 */

		world->shaders["simplex_shader"]->use();
		world->lake->draw(world->shaders["simplex_shader"], world->cam);

		/* Opět zapneme kreslení barev a z-bufferu. */
		glDepthMask(GL_TRUE);
		glColorMask(0xFF, 0xFF, 0xFF, 0xFF);

		/* Stencil nyní ochráníme proti zápisu. */
		glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);

		/*
		 *   A zapneme jeho testování, aby posloužil jako šablona.
		 *   Kreslit se bude jen tam, kde je ve stencilu jednička.
		 */
		glStencilFunc(GL_EQUAL, 1, 0xFF);	// kreslit chci, kdyz najdu jednicku

		/* Ozrcadlíme svět podle osy Y a vykreslíme ho. */
		world->cam->view = glm::scale(world->cam->view, glm::vec3(1.0f, -1.0f, 1.0f));
		drawScene(dt, false);	//nekreslit zem
		world->cam->view = glm::scale(world->cam->view, glm::vec3(1.0f, -1.0f, 1.0f));
	}
	lakeReflection_buffer->unbind();

	/* Refrakce - pohled pod hladinu -> dno */
	lakeBottom_buffer->bind();
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	{
		/* Hodnotu přepíšeme vždy bez ohledu na Z buffer. */
		glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);

		/* Nyní nechceme stencil buffer testovat, ale přepsat vždy na 1. */
		glStencilFunc(GL_ALWAYS, 1, 0xFF);

		/* Do color a z-bufferů nyní nekreslíme, jen do stencilu. */
		glColorMask(0x00, 0x00, 0x00, 0x00);
		glDepthMask(GL_FALSE);

		/*
		 *   Nakreslíme tvar jezírek pomocí shaderu kreslícího simplexový
		 *   šum. On prostě kreslí pixely, kde snoise(uv) >= 0.55, ostatní
		 *   discardne, proto nic nenakreslí do stencilu mimo samotných jezírek.
		 */

		world->shaders["simplex_shader"]->use();
		world->lake->draw(world->shaders["simplex_shader"], world->cam);


		/* Opět zapneme kreslení barev a z-bufferu. */
		glDepthMask(GL_TRUE);
		glColorMask(0xFF, 0xFF, 0xFF, 0xFF);

		/* Stencil nyní ochráníme proti zápisu. */
		glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);

		/*
		 *   A zapneme jeho testování, aby posloužil jako šablona.
		 *   Kreslit se bude jen tam, kde je ve stencilu jednička.
		 */
		glStencilFunc(GL_EQUAL, 1, 0xFF);	// kreslit chci, kdyz najdu jednicku
		world->drawOnlyGround();
	}
	lakeBottom_buffer->unbind();
	glDisable(GL_STENCIL_TEST);


	world->drawHud(); //kresli minimapu	//kdyžtak dát zpět idk

	// bindnu framebuffer
	hdr_buffer->bind();

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	drawScene(dt);

	/* Vodní hladina do scény */
	lake_shader->use();
	lake_shader->changeFloat(dt / 10, "angle");
	lake_shader->changeVec3(world->cam->position, "viewPos");
	lake_shader->texture(lakeReflection_buffer->textures[0], "reflectionMap");
	lake_shader->texture(lakeBottom_buffer->textures[0], "refractionMap");

	world->lake->draw(lake_shader, world->cam);

	/* unbindnu framebuffer */
	hdr_buffer->unbind();


	/*	zrcadlo - framebuffer	*/
//	mirror_buffer->bind();

//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
//	world->cam->cameraMatrices(true);
//	world->draw(dt);

//	mirror_buffer->unbind();

	/* Rozmazání střel */
	blur_shader->use();
	int amount = 6;	//počet rozmazání
	bool horizontal = true, first_iteration = true;
	for(int i = 0; i < amount; i++)
	{
		pingpong_buffers[horizontal]->bind();
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		blur_shader->changeInt(horizontal, "horizontal");
		blur_shader->texture(first_iteration ? hdr_buffer->textures[1] : pingpong_buffers[!horizontal]->textures[0], "image");
		screen->draw(blur_shader, world->cam);	//nakresli na screen quad

		horizontal = !horizontal;
		first_iteration = false;
	}
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	/* Sečtení textur */
	blender_shader->use();
	blender_shader->texture(hdr_buffer->textures[shownColorBuffer], "scene");
	blender_shader->texture(pingpong_buffers[1]->textures[0], "bloomBlur");	//1
	blender_shader->changeFloat(1.5 , "exposure");

	/*framebuffer - kreslí se do něj výsledná scéna a poté se přidají extra efekty*/
	frame_buffer->bind();

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	screen->draw(blender_shader, world->cam);

	frame_buffer->unbind();

	/*	vykresleni obrazovky shaderem	*/
	screen_shader->use();
	//screen_shader->changeInt(1, "mirrored");
	screen_shader->texture(frame_buffer->textures[0], "screenTexture");
	//screen_shader->texture(lakeReflection_buffer->textures[0], "screenTexture");

	screen_shader->changeFloat(dt, "time");
	screen->draw(screen_shader, world->cam);


	/*zrcátko část*/
	/*glDisable(GL_DEPTH_TEST);
	screen_shader->changeInt(-1, "mirrored");
	screen_shader->changeMat4(mirror->getMatrix(), "model");
	screen_shader->texture(mirror_buffer->textures[0], "screenTexture");
//	mirror->draw(screen_shader, world->cam); //kresli zpětný zrcátko
	glEnable(GL_DEPTH_TEST);*/

	/* Zase deaktivuji, ať si ho omylem nepřepíši. */
	glUseProgram(0);
	glBindVertexArray(0);
}

int main()
{
	if(!createWindow(w_width, w_height, "Utah", true, true)) return -1;

	glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

	init();

	glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //grabnutí kurzoru

	/* Hlavní smyčka */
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

		world->update(delta);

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
	delete world;

	glfwTerminate();

	cout << "Finished." << endl;
	return 0;
}

/* todo :
 *
 *		POUZIT DT V KAMERE MOUSE INPUT A V PLAYER MOUSE INPUTU
 *
 *		zoom - scrollováním
 *
 *		kamera nahoru a dolu pomocí hýbání myši, jako to má tom
 *
 *
 *	VYPOCITAT TANGENTU A BITENGANTU V OBJ LODAER
 *		- https://stackoverflow.com/questions/22736543/tangent-space-tangent-binormal-calculation
 *
 *		nápad - přidat extra lichý portál, který udělá něco velice zlomyslného
 *		nápad - air strike
 *		nápad - při vlajce neviditelnost se sám hráč vidí průhledně, ale ostatní ho nevidějí vůbec - potřebný multiplayer
 *
 *		hlavní menu
 *		jezírka
 *		config file
 *
 *
 * bugs:
 *
 *		narážení tankem do rohů budov
 *
 *		při malé velikosti střel lze "prostřelit" zdi arény - easy fix
 *
 *		když skočíš na vršek hranice arény, tak můžeš vyjet
 *
 *		strileni skrz portal
 *
 *		kdyz hrac vyskoci, zmizi z radaru
 *
 *		zmenit kolizi se stenami sveta
 *
 *		když hráč ovláda kameru, může střílet
 *
 */
