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

	bool staticLightSource = true;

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
	Texture* ground_normal_texture;
	Texture* moss_texture;
	Texture* box_texture;
	Texture* boxMetal_texture;
	Texture* brick_normal_texture;
	Texture* brick_texture;
	Texture* grass_texture;

	Texture* depthBrick;
	Texture* depthBrick_normal;
	Texture* depthBrick_height_map;

	TexturePack* wall_texture;
	TexturePack* tank_texture_light;
	TexturePack* tank_texture_dark;
	TexturePack* pFrame_texture;
	TexturePack* metal_texture;

	Shader* lightShader;		//jen stiny, normal
	Shader* cubemap_shader;		//shader na cubemapy
	Shader* png_shader;		//pruhledny shader
	Shader* portal_gate_shader;		//voidShader, pro portaly
	Shader* pyramid_shader;	//lightShader + proceduralne generovany mramor
	Shader* box_shader;		//pro box uprostred, texture + specular
	Shader* normal_light_shader;	//pro brick boxy, texture + moss + normal
	Shader* general_shader;		//texture + specular + normal
	Shader* parallax_box_shader;

	Player* player;

	int worldSize, emptyDistance;
	float angle = 0;

	World(int size);
	~World();

	void draw(double dt);
	void update(double delta);
};

#endif // WORLD_H
