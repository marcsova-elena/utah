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
#include "cubemap.h"

#define POCETBOXU 50
#define POCETPYRAMID 20


class World
{
public:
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

	Box* skybox;

	/* Vytvoříme VAO objekt sdružující buffery a konfiguraci atributů. */

	Cubemap* sky_texture;
	Texture* ground_texture;
	Texture* brick_texture;

	Shader* lightShader;
	Shader* cubemap_shader;

	World(int worldSize);

	void draw(float angle, Camera *cam, glm::mat4 projection);
};

#endif // WORLD_H
