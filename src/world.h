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

	Texture* wall_texture;
	Texture* wallMetal_texture;
	Texture* wallNormal_texture;

	Texture* brick_texture;
	Texture* grass_texture;

	Texture* pyramid_texture;
	Texture* pyramid_metal_texture;
	Texture* pyramid_normal_texture;

	Texture* tank_texture_light;
	Texture* tank_texture_dark;
	Texture* tank_texture_light_metal;
	Texture* tank_texture_light_normal;
	Texture* tank_texture_dark_metal;
	Texture* tank_texture_dark_normal;

	Texture* pFrame_texture;
	Texture* pFrameMetal_texture;
	Texture* pFrameNormal_texture;

	Texture* moss_texture;
	Texture* box_texture;
	Texture* boxMetal_texture;
	Texture* brick_normal_texture;

	Texture* metal_texture;
	Texture* metal_metallic_texture;
	Texture* metal_normal_texture;

	Shader* lightShader;		//jen stiny, normal
	Shader* cubemap_shader;		//shader na cubemapy
	Shader* png_shader;		//pruhledny shader
	Shader* portal_gate_shader;		//voidShader, pro portaly
	Shader* pyramid_shader;	//lightShader + proceduralne generovany mramor
	Shader* box_shader;		//pro box uprostred, texture + specular
	Shader* normal_light_shader;	//pro brick boxy, texture + moss + normal
	Shader* general_shader;		//texture + specular + normal

	Player* player;

	int worldSize, emptyDistance;
	float angle = 0;

	World(int size);
	~World();

	void draw(double dt);
	void update(double delta);
};

#endif // WORLD_H
