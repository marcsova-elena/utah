#include "world.h"

World::World(int worldSize) //vytvoř objekty
{
	pokusny_shader = new Shader("src/vertexProgram.vert","src/fragmentProgram.frag");
	lightShade = new Shader("src/shading.vert","src/shading.frag");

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
			borders[i]->setPosition(0, 0, worldSize * pow(-1, i));
		}
		else
		{
			borders[i]->rotate(90, false, false, true);
			borders[i]->setPosition(worldSize * pow(-1, i), 0, 0);
		}
	}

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
	tank->setPosition(0, 0, 0);
	tank->setScale(10);

	/* vytvoř budovy */
	for (int i = 0; i < POCETBOXU; i++)
	{
		int radius = rand() % 30; //velikost objektu
		int positionX = rand() % worldSize * pow(-1, rand() % 2);
		if (positionX + radius > worldSize) positionX = worldSize - (rand() % 4 * radius + radius);
		if (positionX - radius < -1 * worldSize) positionX = -1 * worldSize + (rand() % 4 * radius + radius);

		int positionZ = rand() % worldSize * pow(-1, rand() % 2);
		if (positionZ + radius > worldSize) positionZ = worldSize - (rand() % 4 * radius + radius);
		if (positionZ - radius < -worldSize) positionZ = -worldSize + (rand() % 4 * radius + radius);

		box[i] = new Box();
		box[i]->setScale(radius);
		box[i]->setPosition(positionX, radius, positionZ);
	}

	/* vytvoř pyramidy */
	for (int i = 0; i < POCETPYRAMID; i++)
	{
		int radius = rand() % 20; //velikost objektu
		int positionX = rand() % worldSize * pow(-1, rand() % 2);
		if (positionX + radius > worldSize) positionX = worldSize - rand() % 5 * radius;
		if (positionX - radius < -worldSize) positionX = -worldSize + rand() % 5 * radius;

		int positionZ = rand() % worldSize * pow(-1, rand() % 2);
		if (positionZ + radius > worldSize) positionZ = worldSize - rand() % 5 * radius;
		if (positionZ - radius < -worldSize) positionZ = -worldSize + rand() % 5 * radius;

		pyramid[i] = new Pyramid();
		pyramid[i]->setScale(radius);
		pyramid[i]->setPosition(positionX, radius, positionZ);
	}
}
void World::draw(float angle, Camera* cam, glm::mat4 projection)
{
	//LIGHTSHADE CAST
	lightShade->use();

	/* ground */
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.specular");
	lightShade->changeMat4(ground->getMatrix(), "model");
	ground->draw(pokusny_shader);

	//tank
	//tank->draw(pokusny_shader);

	/* borders */
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	lightShade->changeVec3({0.275, 0.853, 0.34},"material.specular");
	for (int i = 0; i < 4; i++)
	{
		lightShade->changeMat4(borders[i]->getMatrix(), "model");
		borders[i]->draw(pokusny_shader);
	}

	/*kreslení box*/
	lightShade->changeFloat(angle,"angle");
	lightShade->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	lightShade->changeVec3({0, 0.5, 0.5},"material.ambient");
	lightShade->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	lightShade->changeVec3({0, 0.5, 0.5},"material.diffuse");
	lightShade->changeVec3({1, 1, 1},"light.specular");
	lightShade->changeVec3({0, 0.95, 0.95},"material.specular");
	lightShade->changeVec3(slunce->position,"light.position");
	lightShade->changeVec3(cam->position,"viewPos");
	lightShade->changeMat4(cam->view,"view");
	lightShade->changeMat4(projection,"projection");

	for (int i = 0; i < POCETBOXU; i++)
	{
		lightShade->changeMat4(box[i]->getMatrix(), "model");
		box[i]->draw(pokusny_shader);
	}

	/*  pyramida */
	lightShade->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	lightShade->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	lightShade->changeVec3({0.937, 0.729, 0.035},"material.specular");

	for (int i = 0; i < POCETPYRAMID; i++)
	{
		lightShade->changeMat4(pyramid[i]->getMatrix(), "model");
		pyramid[i]->draw(pokusny_shader);
	}
}
