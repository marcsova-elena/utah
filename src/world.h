#ifndef WORLD_H
#define WORLD_H
#include <list>
#include "box.h"
#include "pyramid.h"
#include "shader.h"
#include "camera.h"	//<glm/glm.hpp> //<glm/ext.hpp>
#include "group.h"
#include "quad.h"
#include "texture.h"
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

	Camera* cam;

	Cubemap* sky_texture;
	Texture* ground_texture;
	Texture* brick_texture;
	Texture* border_texture;

	Shader* lightShader;
	Shader* cubemap_shader;

	World(int worldSize);

	void draw(float angle, glm::mat4 projection);
};

#endif // WORLD_H
