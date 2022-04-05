#include "world.h"

World::World(int size) //vytvoř objekty
{
	worldSize = size;

	//shadery
	lightShader = new Shader("src/shaders/shading.vert","src/shaders/shading.frag");
	cubemap_shader = new Shader("src/shaders/cubemap.vert", "src/shaders/cubemap.frag");
	png_shader = new Shader("src/shaders/transparent.vert", "src/shaders/transparent.frag");

	border_texture = new Texture("data/borders.jpe");
	brick_texture = new Texture("data/Tileable_Bricks_01_Diffuse.png");
	ground_texture = new Texture("data/Ground_Dirt_007_SD/Ground_Dirt_007_basecolor.jpg");
	wall_texture = new Texture("data/Concrete_Wall_008_SD/Concrete_Wall_008_basecolor.jpg");
	grass_texture = new Texture("data/grass.png", GL_CLAMP_TO_EDGE);

	sky_texture = new Cubemap("data/skybox/%d.jpg");

	cam = new Camera(0, 5, 0);
	player = new Player();

	/* arena */
	ground = new Quad();
	ground->setPosition(0, 0, 0);
	ground->rotate(90, false, true, false);
	ground->setScale(worldSize, 0, worldSize);

	for (int i = 0; i < 4; i++)
	{
		borders[i] = new Quad();
		borders[i]->setScale(worldSize, 10, worldSize);
		if (i < 2)
		{
			borders[i]->rotate(90, false, false, true);
			borders[i]->setPosition(worldSize * pow(-1, i), 10, 0);
		}
		else
			borders[i]->setPosition(0, 10, worldSize * pow(-1, i));
	}

	/* vytvoř trávu*/
	int radius[POCETTRSU];
	float positionX[POCETTRSU];
	float positionZ[POCETTRSU];

	for(int j = 0; j < POCETTRSU; j++)
	{
		radius[j] = rand() % 3 + 3;
		positionX[j] = rand() % worldSize * pow(-1, rand() % 2); //random generuj do rozpětí celého pole
		if (positionX[j] + 2 * radius[j] > worldSize) positionX[j] = worldSize - 2 * radius[j] - rand() % (2 * radius[j]);
		if (positionX[j] - 2 * radius[j] < -worldSize) positionX[j] = -worldSize + 2 * radius[j] + rand() % (2 * radius[j]);

		positionZ[j] = rand() % worldSize * pow(-1, rand() % 2);
		if (positionZ[j] + 2 * radius[j] > worldSize) positionZ[j] = worldSize - 2 * radius[j] - rand() % (2 * radius[j]);
		if (positionZ[j] - 2 * radius[j] < -worldSize) positionZ[j] = -worldSize + 2 * radius[j] + rand() % (2 * radius[j]);
		for(int i = 0; i < POCETTRAVYVTRSU; i++)
		{
			grass[j][i] = new Quad();
			grass[j][i]->setScale(radius[j]);
			grass[j][i]->setPosition(positionX[j] + (rand() % (2 * radius[j]) - radius[j]), radius[j], positionZ[j] + (rand() % (2 * radius[j]) - radius[j]));
			grass[j][i]->rotate(rand() % 360, false, false, true);
		}
	}

	//skybox
	skybox = new Box();

	/* vytvoř budovy */
	for (int i = 0; i < POCETBOXU; i++)										//předělat výpočet
	{
		int height = rand() % 2 * 10 + 10;
		int radius = (rand() % 10) + 10; //velikost objektu
		int positionX = rand() % worldSize * pow(-1, rand() % 2);
		if (positionX + radius > worldSize) positionX = worldSize - (rand() % 4 * radius + radius);
		if (positionX - radius < -1 * worldSize) positionX = -1 * worldSize + (rand() % 4 * radius + radius);

		int positionZ = rand() % worldSize * pow(-1, rand() % 2);
		if (positionZ + radius > worldSize) positionZ = worldSize - (rand() % 4 * radius + radius);
		if (positionZ - radius < -worldSize) positionZ = -worldSize + (rand() % 4 * radius + radius);

		box[i] = new Box();
		box[i]->setScale(radius, height, radius)->setPosition(positionX, height, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 360;
			box[i]->rotate(float(angle), false, false, true);
		}
	}

	/* vytvoř pyramidy */
	for (int i = 0; i < POCETPYRAMID; i++)
	{
		int radius = (rand() % 10) + 10; //velikost objektu
		int positionX = rand() % worldSize * pow(-1, rand() % 2);
		if (positionX + sqrt(radius * radius * 5 / 4) > worldSize) positionX = worldSize - (2 * sqrt(radius * radius * 5 / 4) + rand() % radius);
		if (positionX - sqrt(radius * radius * 5 / 4) < -worldSize) positionX = -worldSize + (2 * sqrt(radius * radius * 5 / 4) + rand() % radius);

		int positionZ = rand() % worldSize * pow(-1, rand() % 2);
		if (positionZ + sqrt(radius * radius * 5 / 4) > worldSize) positionZ = worldSize - (2 * sqrt(radius * radius * 5 / 4) + rand() % radius);
		if (positionZ - sqrt(radius * radius * 5 / 4) < -worldSize) positionZ = -worldSize + (2 * sqrt(radius * radius * 5 / 4) + rand() % radius);

		pyramid[i] = new Pyramid();
		pyramid[i]->setScale(radius)->setPosition(positionX, radius, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 360;
			pyramid[i]->rotate(float(angle), false, false, true);
		}
	}
}

void World::draw()
{
	/*skybox*/
	glm::mat4 cam_view_bak = cam->view;	//zaloha pozice kamery
	cam->view = glm::mat4(glm::mat3(cam->view));	//zahod zmenu pozice kamery

	glDepthMask(GL_FALSE);	//vypnuti z-bufferu -> skybox nema vzdalenost
	cubemap_shader->use();

	sky_texture->bind();
	skybox->draw(cubemap_shader, cam);

	glDepthMask(GL_TRUE);	//zapnuti z-bufferu
	cam->view = cam_view_bak;

	//lightShader CAST
	lightShader->use();
	brick_texture->bind();	//vykreslovani brick texturou

	/*kreslení box*/
	lightShader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	lightShader->changeVec3({0, 0.5, 0.5},"material.ambient");
	lightShader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	lightShader->changeVec3({0, 0.5, 0.5},"material.diffuse");
	lightShader->changeVec3({1, 1, 1},"light.specular");
	lightShader->changeVec3({0, 0.95, 0.95},"material.specular");
	lightShader->changeVec3(glm::vec3(-worldSize, worldSize/2, -worldSize),"light.position");
	lightShader->changeVec3(cam->position,"viewPos");

	for (int i = 0; i < POCETBOXU; i++)
	{
		lightShader->changeMat4(box[i]->getMatrix(), "model");
		box[i]->draw(lightShader, cam);
	}

	//tank
	player->draw(lightShader, cam);

	/*  pyramida */
	lightShader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	lightShader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	lightShader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	for (int i = 0; i < POCETPYRAMID; i++)
	{
		lightShader->changeMat4(pyramid[i]->getMatrix(), "model");
		pyramid[i]->draw(lightShader, cam);
	}

	/* ground */
	ground_texture->bind();
	lightShader->changeVec2({20,20},"uv_resize"); //zmen uv souradnice zeme
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.specular");
	ground->draw(lightShader, cam);
	lightShader->changeVec2({1, 1},"uv_resize"); //zmen uv souradnice zeme

	/* borders */
	wall_texture->bind();
	lightShader->changeVec2({50, 1}, "uv_resize"); //zmen uv souradnice zeme
	for (int i = 0; i < 4; i++)
	{
		borders[i]->draw(lightShader, cam);
		lightShader->changeMat4(borders[i]->getMatrix(), "model");
	}
	lightShader->changeVec2({1, 1},"uv_resize");

	/* grass */
	grass_texture->bind();
	png_shader->use();
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	for (int j = 0; j < POCETTRSU; j++)
		for(int i = 0; i < POCETTRAVYVTRSU; i++)
			grass[j][i]->draw(png_shader, cam);
	glDisable(GL_BLEND);
}

void World::update(double delta)
{
	/* update camera */
	if(cam->freecam)
		cam->cameraUpdate(delta);
	else
	/* tank/player movement */
		player->movement(delta, cam);
}

World::~World()
{
	for(auto i : box)	delete i;
	for(auto i : pyramid)	delete i;
	for(auto i : borders)	delete i;
	for (int j = 0; j < POCETTRSU; j++)
		for(int i = 0; i < POCETTRAVYVTRSU; i++)
			delete grass[j][i];

	delete skybox;
	delete ground;
	delete cam;

	delete sky_texture;
	delete ground_texture;
	delete wall_texture;
	delete brick_texture;
	delete border_texture;

	delete lightShader;
	delete cubemap_shader;
	delete png_shader;

	delete player;
}
