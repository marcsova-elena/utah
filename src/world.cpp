#include "world.h"

World::World(int worldSize) //vytvoř objekty
{
	//shadery
	lightShader = new Shader("src/shaders/shading.vert","src/shaders/shading.frag");
	cubemap_shader = new Shader("src/shaders/cubemap.vert", "src/shaders/cubemap.frag");

	border_texture = new Texture("data/borders.jpe");
	brick_texture = new Texture("data/Tileable_Bricks_01_Diffuse.png");
	ground_texture = new Texture("data/Ground_Dirt_007_SD/Ground_Dirt_007_basecolor.jpg");
	wall_texture = new Texture("data/Concrete_Wall_008_SD/Concrete_Wall_008_basecolor.jpg");
	sky_texture = new Cubemap("data/skybox/%d.jpg");

	cam = new Camera(0, 5, 0);

	player = new Player();

	/* arena */
	ground = new Quad();
	ground->setPosition(0, 0, 0);
	ground->setScale(worldSize, 0, worldSize);

	for (int i = 0; i < 4; i++)
	{
		borders[i] = new Quad();
		borders[i]->setScale(worldSize, 10, worldSize);
		if (i < 2)
		{
			borders[i]->rotate(90, true, false, false);
			borders[i]->setPosition(0, 10, worldSize * pow(-1, i));
		}
		else
		{
			borders[i]->rotate(90, false, false, true);
			borders[i]->setPosition(worldSize * pow(-1, i), 10, 0);
		}
	}

	//skybox
	skybox = new Box();

	/* vytvoř budovy */
	for (int i = 0; i < POCETBOXU; i++)
	{
		int radius = (rand() % 20) + 3; //velikost objektu
		int positionX = rand() % worldSize * pow(-1, rand() % 2);
		if (positionX + radius > worldSize) positionX = worldSize - (rand() % 4 * radius + radius);
		if (positionX - radius < -1 * worldSize) positionX = -1 * worldSize + (rand() % 4 * radius + radius);

		int positionZ = rand() % worldSize * pow(-1, rand() % 2);
		if (positionZ + radius > worldSize) positionZ = worldSize - (rand() % 4 * radius + radius);
		if (positionZ - radius < -worldSize) positionZ = -worldSize + (rand() % 4 * radius + radius);

		box[i] = new Box();
		box[i]->setScale(radius)->setPosition(positionX, radius, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 360;
			box[i]->rotate(float(angle), false, true, false);
		}
	}

	/* vytvoř pyramidy */
	for (int i = 0; i < POCETPYRAMID; i++)
	{
		int radius = rand() % 20 + 3; //velikost objektu
		int positionX = rand() % worldSize * pow(-1, rand() % 2);
		if (positionX + radius > worldSize) positionX = worldSize - rand() % 5 * radius;
		if (positionX - radius < -worldSize) positionX = -worldSize + rand() % 5 * radius;

		int positionZ = rand() % worldSize * pow(-1, rand() % 2);
		if (positionZ + radius > worldSize) positionZ = worldSize - rand() % 5 * radius;
		if (positionZ - radius < -worldSize) positionZ = -worldSize + rand() % 5 * radius;

		pyramid[i] = new Pyramid();
		pyramid[i]->setScale(radius)->setPosition(positionX, radius, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 360;
			pyramid[i]->rotate(float(angle), false, true, false);
		}
	}
}
World::~World()
{
	for(auto i : box)	delete i;
	for(auto i : pyramid)	delete i;
	for(auto i : borders)	delete i;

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

	delete player;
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
	lightShader->changeVec3(glm::vec3(0, 25, 0),"light.position");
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
	for (int i = 0; i < 4; i++)
	{
		if (i < 2)
			lightShader->changeVec2({1, 50},"uv_resize"); //zmen uv souradnice zeme
		else
			lightShader->changeVec2({50, 1},"uv_resize"); //zmen uv souradnice zeme

		borders[i]->draw(lightShader, cam);
		lightShader->changeMat4(borders[i]->getMatrix(), "model");
	}
	lightShader->changeVec2({1, 1},"uv_resize"); //zmen uv souradnice zeme
}
void World::update(double delta)
{
	/* update camera */
	cam->cameraUpdate(delta);

	/* tank/player movement */
	player->movement(delta);
}
