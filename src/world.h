#ifndef WORLD_H
#define WORLD_H
#include <list>
#include "pyramid.h"
#include "shader.h"
#include "camera.h"	//<glm/glm.hpp> //<glm/ext.hpp>
#include "quad.h"
#include "texture.h"
#include "cubemap.h"
#include "player.h"	//box.h group.h
#include "objloader.h"
#include "teleport.h"
#include "flag.h"

#define POCETBOXU 50
#define POCETPYRAMID 20
#define POCETTRSU 85000
#define POCETPORTALU 12
#define POCETVLAJEK 50

class World
{
public:

	bool staticLightSource = false;

	Quad *ground;
	Quad *borders[4];

	Quad *grass;

	Box *box[POCETBOXU];
	Pyramid *pyramid[POCETPYRAMID];
	Teleport *portals[POCETPORTALU];
	Flag* flags[POCETVLAJEK];

	Box* skybox;

	Box* boxbox;

	glm::vec3 lightposition;

	Camera* cam;

	Cubemap* sky_texture;
	Texture* ground_texture;
	Texture* wall_texture;
	Texture* wallMetal_texture;
	Texture* brick_texture;
	Texture* border_texture;
	Texture* grass_texture;
	Texture* tank_texture_light;
	Texture* tank_texture_dark;
	Texture* tank_texture_light_metal;
	Texture* tank_texture_dark_metal;
	Texture* pFrame_texture;
	Texture* moss_texture;
	Texture* box_texture;
	Texture* boxMetal_texture;
	Texture* normal_light_texture;

	Shader* lightShader;
	Shader* cubemap_shader;
	Shader* png_shader;
	Shader* portal_gate_shader;
	Shader* pyramid_shader;
	Shader* moss_shader;
	Shader* box_shader;
	Shader* normal_light_shader;

	Player* player;

	int worldSize, emptyDistance;
	float angle = 0;

	World(int size);
	~World();

	void draw(double dt);
	void update(double delta);
};

#endif // WORLD_H
