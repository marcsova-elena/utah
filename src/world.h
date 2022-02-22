#ifndef WORLD_H
#define WORLD_H
#include <list>
#include "box.h"
#include "pyramid.h"
#include "shader.h"
#include "camera.h"
#include "group.h"
#include "quad.h"
#include "texture.h"
#include <glm/glm.hpp>
#include <glm/ext.hpp>

#define POCETBOXU 50
#define POCETPYRAMID 20


class World
{
public:

	Box *slunce;
	Quad *ground;
	Quad *borders[4];

	Box *box[POCETBOXU];
	Pyramid *pyramid[POCETPYRAMID];

	//tank
	Group* tank;
	Group* turret;
	Box* tank_head;
	Box* tank_body;
	Box* tank_cannon;

	/* Vytvoříme VAO objekt sdružující buffery a konfiguraci atributů. */
	Shader* pokusny_shader;
	Shader* lightShade;
	Texture* ground_texture;
	Texture* brick_texture;

	World(int worldSize);
	void draw(float angle, Camera *cam, glm::mat4 projection);
};

#endif // WORLD_H
