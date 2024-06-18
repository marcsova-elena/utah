#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <unordered_map>

#include "world.h"	//pyramid.h //texture.h //<glm/glm.hpp> //<glm/ext.hpp>s
#include "enet.h"

using namespace std;

GLFWwindow * glfw_window = NULL;
bool keep_running = true;

bool cursor_grabbed = true; //pokud false, tak se na začátku musí dvakrát zmáčknout g, aby se ukázal kurzor
bool fullscreen = false;
int xpos;
int ypos;
int worldSize_x = 500;
int worldSize_y = 500;

Shader* screen_shader;
Shader* blur_shader;
Shader* blender_shader;
Shader* lake_shader;
Shader* irradiance_shader;
Shader* brdf_shader;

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
bool joinGame = false;	//hrac zmackl tlacitko a chce se pripojit do hry

/* --- Internetové proměnné --- */
bool connected = false;  //temp, aby slo zatim debugovat i offline
ENetHost* client;
ENetAddress address;
const char addressName[] = "192.168.1.8";	//adresa počítače se serverem
ENetEvent event;
ENetPeer *peer;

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
    if(key == GLFW_KEY_V && action == GLFW_PRESS && connected)	//&& connected	//chci se pripojit do hry
	{
		joinGame = true;
		if(world->cam->freecam) world->cam->freecam = false;
		else world->cam->freecam = true;
	}
    //ma nastat az po prideleni tanku todo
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
	/*   mapě si sečteme všechno světlo dopadající na určitý pixel objektu.
	*/

   world->irradianceMap = new Cubemap(32, GL_TEXTURE10, GL_LINEAR);
   Framebuffer capture2(32, 32, 0, 0, 0, true);

   irradiance_shader->use();
   irradiance_shader->texture(world->sky_texture, "environmentMap");
   irradiance_shader->changeMat4(glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f), "projection");

   glViewport(0, 0, 32, 32);
   capture2.bind();
	if(world)	//temp
	{
		if(world->cam->freecam)
			world->cam->mouseInput(window, xpos, ypos, delta);
		else
			world->player->mouseInput(window, xpos, delta, world->cam);
	}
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
	cout << "Renderer: NVIDIA GeForce 4090 SUPER" << endl;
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
void init(int worldX, int worldY)
{
	/* Zapneme Z-buffer */
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);

    //glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); //grabnutí kurzoru

	world = new World(worldX, worldY, connected);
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
	brdf_shader = new Shader("src/shaders/brdf.vert", "src/shaders/brdf.frag");
	irradiance_shader = new Shader("src/shaders/cubemap.vert", "src/shaders/irradiance.frag");

	hdr_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 2);
	frame_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE3);
	//mirror_buffer = new Framebuffer(w_width, w_height);
	lakeBottom_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE4);
	lakeReflection_buffer = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE5);

	pingpong_buffers[0] = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE2, false);
	pingpong_buffers[1] = new Framebuffer(w_width, w_height, GL_RGBA16F, 1, GL_TEXTURE2, false);

	/* PBR - připravíme view matice pro zachycení projekce na cubemapu okolí. */
	glm::mat4 captureViews[] =
	{
		glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3( 1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
		glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
		glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3( 0.0f,  1.0f,  0.0f), glm::vec3(0.0f,  0.0f,  1.0f)),
		glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3( 0.0f, -1.0f,  0.0f), glm::vec3(0.0f,  0.0f, -1.0f)),
		glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3( 0.0f,  0.0f,  1.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
		glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3( 0.0f,  0.0f, -1.0f), glm::vec3(0.0f, -1.0f,  0.0f))
	};

	/*
	 *   PBR - vygenerujeme osvětlovací mapu pro osvětlení difusním IBL. To
	 *   je vlastně textura vzniklá z obrazu oblohy. Když se podíváme určitým
	 *   směrem na cubemapu s oblohou, dostaneme barvu pixelu v daném směru.
	 *   Na libovolný pixel na objektu ale dopadá světlo ne z jednoho pixelu
	 *   oblohy, ale rovnou ze všech po celé polokouli oblohy. Nejvíce z pixelu
	 *   kolmo nad plochou objektu, z pixelů stranou pak méně. V osvětlovací
	 *   mapě si sečteme všechno světlo dopadající na určitý pixel objektu.
	 */

	world->irradianceMap = new Cubemap(32, GL_TEXTURE10, GL_LINEAR);
	Framebuffer capture2(32, 32, 0, 0, 0, true);

	irradiance_shader->use();
	irradiance_shader->texture(world->sky_texture, "environmentMap");
	irradiance_shader->changeMat4(glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f), "projection");

	glViewport(0, 0, 32, 32);
	capture2.bind();
	for(unsigned int i = 0; i < 6; i++)
	{
		irradiance_shader->changeMat4(captureViews[i], "view");
		capture2.attach(world->irradianceMap, i, 0);
		capture2.clear();

		world->skybox->draw(irradiance_shader, NULL);
	}
	capture2.unbind();

	/*
	 *   PBR - odraz okolí, který potřebujeme pro spekulární část IBL, vykreslíme
	 *   do cubemapy a to pro několik různých úrovních drsnosti materiálu (roughness),
	 *   pro které jsou postupně více a více rozmazané. Tyto úrovně jsou uloženy v mip
	 *   mapách.
	 */
	Framebuffer capture(512, 512, 0, 0, 0, true);
	world->prefilterMap = new Cubemap(512, GL_TEXTURE9);

	Shader* prefilterShader = new Shader("src/shaders/prefilter.vert", "src/shaders/prefilter.frag");
	prefilterShader->use();
	prefilterShader->changeMat4(glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f), "projection");
	prefilterShader->texture(world->sky_texture, "environmentMap");

	capture.bind();
	unsigned int maxMipLevels = 5;
	for(unsigned int mip = 0; mip < maxMipLevels; ++mip)
	{
		capture.resize(512 >> mip, 512 >> mip);
		prefilterShader->changeFloat((float)mip / (maxMipLevels - 1), "roughness");

		for(unsigned int i = 0; i < 6; ++i)
		{
			prefilterShader->changeMat4(captureViews[i], "view");

			capture.attach(world->prefilterMap, i, mip);
			capture.clear();

			world->skybox->draw(prefilterShader, NULL);
		}
	}
	capture.unbind();

	/* PBR - vygenerujeme 2D LUT obsahující výsledky BRDF rovnic. */
	world->brdf_buffer = new Framebuffer(512, 512, GL_RG16F, 2, true, GL_TEXTURE8);

	glViewport(0, 0, 512, 512);
	world->brdf_buffer->clear();

	brdf_shader->use();
	screen->draw(brdf_shader, world->cam);

	world->brdf_buffer->unbind();

	/* Vrátíme normální celoobrazovkový viewport. */
	glViewport(0, 0, world->cam->width, world->cam->height);

}
int joinServer()
{
    /* Pripojeni se na server */
    enet_address_set_host(&address, addressName);
    address.port = 1235;	//port na kterém se připojuji - musí být stejný se serverem
    /* Initiate the connection, allocating the two channels 0 and 1. */
    peer = enet_host_connect(client, &address, 2, 0);
    if(peer == NULL)    //chybová hláška
    {
        printf("No available peers for initiating an ENet connection\n");
        exit(EXIT_FAILURE);
    }
    /* Pokud se server po 5 sekundach nepripoji nebo nastane disconnect event */
    char succeed_msg[50];
    if(enet_host_service(client, &event, 5000) <= 0 || event.type != ENET_EVENT_TYPE_CONNECT)
    {
        enet_peer_reset(peer);
		sprintf(succeed_msg, "Connection to %s failed.\n", addressName);
        puts(succeed_msg);
        cleanup(client);
        return -1;  //TEMP - quits the application
    }
    /* Jinak se pocitac pripojil na server a muze se dal pokracovat */
    //Posilani potvrzujici zpravy
    else
    {
		sprintf(succeed_msg, "Connection to %s succeeded.\n", addressName);
        puts(succeed_msg);
        connected = true;
    }
    return 1;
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

		world->simplex_shader->use();
		world->lake->draw(world->simplex_shader, world->cam);
		world->lake->setPosition(0, 0.01, 0);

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

		world->simplex_shader->use();
		world->lake->draw(world->simplex_shader, world->cam);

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
void addPlayerId(std::unordered_map<int, int> &id_map, int id)	//todo dat mimo main
{
    id_map[id] = world->enemies.size();	//prida do hashmapy podle id novy index enemaka, ktery je velikosti vektoru enemies
    world->enemies.push_back(new Enemy(POCETVLAJEK));   //pak pusne noveho enemaka do enemies vektoru, avšak index je -1, kvuli cislovani od 0
}
void packetParsing(char* packetData, std::unordered_map<int, int> &id_map)
{
    /*
        PACKET STRUCTURE

		Server packet with world info - "world %d %d"
        Server giving the player his id - "your id %d"
        Server announcing a new player and his id - "enemy id %d"

        Packet with another players movement udpate - "%d(id) t ..."
        Packet

    */

    int i_enemy;	//index ve vectoru enemies hrace, s jehoz packetem prave pracuji
    printf("%s\n", packetData);	//temp print stringu packetdata
	int lenght = event.packet->dataLength;
	int n = 0;

    /* Speciální packety - velikost a setup světa, vlastní id hráče, id nového hráče když se připojí... */
    int worldX, worldY; //size of the world
	if(sscanf(packetData, "world %d, %d", &worldX, &worldY) == 2)
    {
		printf("Packet about world info recieved\n");
		printf("Init completed succesfuly\n");

		char* packetLine = strtok(packetData, "\n");
		world->parseWorldInfo(packetLine);	//gives the rest of the packet to the world for parsing

		printf("World packet parsed succesfuly\n");
        return;
    }

    int id;	//id hrace, co odeslal packet
    if(sscanf(packetData, "your id %d\n", &id) == 1)    //packet s vlastnim id, ktery server posle po zazadani
    {
        world->player->id = id;
		printf("moje id - %d\n", id);
        return;
    }
    else if(sscanf(packetData, "enemy id %d\n", &id) == 1)  //pripojil se novy hrac
    {
        printf("id noveho enemaka - %d\n", id);
        addPlayerId(id_map, id);    //adds the new id into the hashmap
        return;	//pak uz muzeme breaknou ze switche, to je s packetem vse
    }

    /* Normální parsing bězných packetů */
    if(sscanf(packetData, "%d", &id) == 1)  //cteni id ze zacatku packetu
	{
		while(packetData[n] != ' ' && n < lenght)	//"odstrani" jiz zbytecne informace o id
			n++;
		n++;	//jeste jeden preskok pres mezeru
        printf("read a packet id - %d\n", id);
    }
    else return;	//jinak chyba, breakne z cyklu

    //Prace s ID
    if(id == world->player->id) return;	//abych necetla sve packety - pojistka (server by je správně neměl posílat)
    if(id_map.find(id) == id_map.end())	//not present in map -> pokud se objevi packety od noveho id, od ktereho neprisel uvitaci packet, tak jej prida a vytvori noveho enemaka (nemelo by se dit)
        addPlayerId(id_map, id);
    i_enemy = id_map[id];	//nastavy index ve vektoru enemies podle klice id z hashmapy

    if(packetData[n] == 't')		//pozicni packet
        world->enemies[i_enemy]->movement(packetData + n + 2);    //posle do funkce string packetu bez id a identifikace packetu
    else if(packetData[n] == 's')		//packet s informacema o strelach
        world->enemies[i_enemy]->bulletMovement(packetData + n + 2);

    enet_packet_destroy(event.packet);	/* Clean up the packet now that we're done using it. */
}
void packetSending()
{
    char player_shotsInfo[100];	//zprava s informacema o strelach
    if(joinGame)
    {
        send_packet("gmt", 3+1, peer);	//give me a tank -> pošle serveru zprávu, že si přeje dostat tank (předtím ve spectator módu)
        joinGame = false;	//nedavat na true :O
    }
	else if(world && world->player->id != -1)    //informační packety o svém tanku posílám pouze, pokud jsem ve hře a mám tank (mám své ID)
    {
        sprintf(player_shotsInfo, "%d s %ld\n", world->player->id, world->player->shots.size());
        string m = player_shotsInfo;

        for(auto it = world->player->shots.begin(); it != world->player->shots.end(); it++)
        {
            char info[150];
            sprintf(info, "%f, %f, %f\n", (*it)->pos.x, (*it)->pos.y, (*it)->pos.z);
            m += info;
        }
        send_packet(m, peer);    //posle packet o svych strelach	//problem - zmeneno na m - vyres budes vedet
        send_packet(world->player->formatMessage(), peer);  //posle packet o sve poloze
    }
}
int main()
{
	if(!createWindow(w_width, w_height, "Utah", true, true)) return -1;

	init(worldSize_x, worldSize_y);

	/* Initializace enet knihovny */
	if(initialization(&client) != 0)
		printf("Enet initialization failed\n"); //prozatim se nic nestane, pote muzeme nejak resit

	/* Pripojeni se na server */
	if(joinServer() == -1) return -1;    //temp vraci int, potom by mel normalne byt void

	/* Hlavní smyčka */
	char* packetData; //string obsahující informace o packetu
	std::unordered_map<int, int> id_map;

	double old_time = glfwGetTime();
	double total_time = 0;
	int ticks = 0;
	double max_delta = 0;

	while (keep_running && !glfwWindowShouldClose(glfw_window))
    {
        while(connected && enet_host_service(client, &event, 0) > 0)	//kontrolovani eventu ze serveru => projede se kdyz prisli packety
		{
			printf("Packet checking\n");
            switch(event.type)
			{
            case ENET_EVENT_TYPE_RECEIVE:   //prisel packet
				packetData = (char*)event.packet->data;	//string s obsahem packetu
				packetParsing(packetData, id_map);
				break;
			case ENET_EVENT_TYPE_DISCONNECT:    //hrac (ty) se odpojil
				puts("Disconnection succeeded.\n");
				connected = false;
				break;
            case ENET_EVENT_TYPE_NONE:
                break;
            case ENET_EVENT_TYPE_CONNECT:
                break;
            }
        }
        if(connected)   //packety hráč posílá pouze, pokud je připojen na server a je ve hře (má své ID)  - temp
            packetSending();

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

    /* Clean up */
	glfwDestroyWindow(glfw_window);
	glfw_window = NULL;
	delete world;
	cleanup(client);	//internetový cleanup
	glfwTerminate();
	cout << "Finished." << endl;
	return 0;
}

/*
			put everything in functions
            handle wanting to join into a server and creating stuff myself
			empty distance doesnt work
*/

/* todo :
 *
 *		POUZIT DT V KAMERE MOUSE INPUT A V PLAYER MOUSE INPUTU jestli neni idk
 *
 *		nápad - přidat extra lichý portál, který udělá něco velice zlomyslného
 *		nápad - air strike
 *		nápad - při vlajce neviditelnost se sám hráč vidí průhledně, ale ostatní ho nevidějí vůbec - potřebný multiplayer
 *		nápad - S H R E K využití
 *
 *      text, zvuky
 *		hlavní menu
 *		jezírka (hloubka)
 *		config file
 *      odendat specificke blender body promenne a nahrat je do jedne
 *      pridat spectate, spectatovani hracu
 *
 *      predelat objekty do group a ty kreslit dohromady -> each pomoci lambda funkce a add to groupy, prerender pro jednotlive veci
 *
 *
 * bugs:
 *
 *		narážení tankem do rohů budov -> update : kolize nefunkční jen při nízkých fps - jak světa tak krychlí
 *			-> mozna problem se skalovanim rychlosti viz. skoceni na portal
 *
 *		při malé velikosti střel lze "prostřelit" zdi arény
 *
 *		když skočíš na vršek hranice arény, tak můžeš vyjet
 *
 *		strileni skrz portal
 *
 *		když hráč ovláda kameru, může střílet - idk jestli stale problem???
 *
 *      da se strilet pres steny, kdyz je hrac tesne vedle nich
 */
