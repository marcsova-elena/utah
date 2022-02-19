#include "world.h"

World::World() //vytvoř objekty,nabarvi je, naškáluj je, otoč je, posuň je,
{
	pokusny_shader = new Shader("src/vertexProgram.vert","src/fragmentProgram.frag");
	lightShader = new Shader("src/shading.vert","src/shading.frag");

	slunce = new Box(); //osvětlení - možná smažem
	slunce->setPosition(10.0, 10.0, 10.0);
	slunce->setScale(0.25);

	arena = new Quad(); //hřiště by mělo být tisíc na tisíc
	arena->setPosition(0, 0, 0);
	arena->setScale(500, 0, 500);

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

	/* vytvoř budovy */
	for (int i = 0; i < POCETBOXU; i++)
	{
		box[i] = new Box();
		box[i]->setPosition(rand() % 300, 0.0, rand() % 300); //časem místo 30 bude 1000
		box[i]->setScale(rand() % 5);
	}

	/* vytvoř pyramidy */
	for (int i = 0; i < POCETPYRAMID; i++)
	{
		pyramid[i] = new Pyramid();
		pyramid[i]->setPosition(rand() % 300, 0.0, rand() % 300); //časem by mělo být tisíc asi?
		pyramid[i]->setScale(rand() % 5);
	}
}
void World::draw(float angle, Camera* cam, glm::mat4 projection)
{
	//pokusny shader - temporary
	pokusny_shader->use();

	/*slunce */
	pokusny_shader->changeFloat(angle,"angle");
	pokusny_shader->changeMat4(slunce->getMatrix(), "model");
	pokusny_shader->changeMat4(cam->view,"view");
	pokusny_shader->changeMat4(projection,"projection");
	slunce->setPosition(5 * sin(angle), 2 * cos(angle), 5 * cos(angle));
	slunce->draw();

	//light shader cast
	lightShader->use();

	/* arena */
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.specular");
	lightShader->changeMat4(arena->getMatrix(), "model");
	arena->draw();

	/*kreslení box*/
	lightShader->changeFloat(angle,"angle");
	lightShader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	lightShader->changeVec3({0, 0.5, 0.5},"material.ambient");
	lightShader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	lightShader->changeVec3({0, 0.5, 0.5},"material.diffuse");
	lightShader->changeVec3({1, 1, 1},"light.specular");
	lightShader->changeVec3({0, 0.95, 0.95},"material.specular");
	lightShader->changeVec3(slunce->position,"light.position");
	lightShader->changeVec3(cam->position,"viewPos");
	lightShader->changeMat4(cam->view,"view");
	lightShader->changeMat4(projection,"projection");

	for (int i = 0; i < POCETBOXU; i++)
	{
		lightShader->changeMat4(box[i]->getMatrix(), "model");
		box[i]->draw();
	}

	/*  pyramida */
	lightShader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	lightShader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	lightShader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	for (int i = 0; i < POCETPYRAMID; i++)
	{
		lightShader->changeMat4(pyramid[i]->getMatrix(), "model");
		pyramid[i]->draw();
	}

}
