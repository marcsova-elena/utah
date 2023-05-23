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
#include "hud.h"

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
	Quad *lake;

	Box *box[POCETBOXU];
	Pyramid *pyramid[POCETPYRAMID];
	Teleport *portals[POCETPORTALU];
	Flag* flags[POCETVLAJEK];

	Box* skybox;

	Box* boxbox;

	glm::vec3 lightposition;

	Camera* cam;
	Hud* hud;


	Cubemap* sky_texture;

	Texture* ground_albedo;
	Texture* ground_normal;
	Texture* ground_metallic;
	Texture* ground_roughness;
	Texture* ground_ao;
	Texture* ground_opacity;

	Texture* moss_texture;
	Texture* box_texture;
	Texture* boxMetal_texture;
	Texture* brick_normal_texture;
	Texture* brick_texture;
	Texture* grass_texture;
	Texture* depthBrick;
	Texture* depthBrick_normal;
	Texture* depthBrick_depth_map;

	TexturePack* wall_texture;
	TexturePack* tank_texture_light;
	TexturePack* tank_texture_dark;
	TexturePack* pFrame_texture;
	TexturePack* metal_texture;
	TexturePack* flagCloth_texture;

	Shader* pbr_shader;	//physically based rendering
	Shader* light_shader;		//jen stiny, normal
	Shader* cubemap_shader;		//shader na cubemapy
	Shader* png_shader;		//pruhledny shader
	Shader* portal_gate_shader;		//voidShader, pro portaly
	Shader* pyramid_shader;	//light_shader + proceduralne generovany mramor
	Shader* metallic_shader;		//pro box uprostred, texture + specular
	Shader* normal_box_shader;	//pro brick boxy, texture + moss + normal
	Shader* general_shader;		//texture + specular + normal
	Shader* parallax_box_shader;
	Shader* opacity_shader;	//texture + normal + opacitymap
	Shader* mono_shader; //růžová střela rozmazaná
	Shader* hud_shader; //hud - minimapa
	Shader* simplex_shader; //jezirka

	Player* player;

	/* Objekty z blenderu */
	ObjLoader* shrek;
	Texture* shrekHead_texture;
	Texture* shrekBody_texture;
	Texture* shrekHead_normalTexture;
	Texture* shrekBody_normalTexture;

	ObjLoader* kamarádŽertoň;
	Texture* žertoňovaTextura;
	Texture* žertoňovaNormalTextura;



	int worldSize, emptyDistance;
	float angle = 0;

	World(int size);
	~World();

	void draw(double dt, bool drawGround = true);
	void drawHud();
	void update(double delta);
	void drawOnlyGround();
};

#endif // WORLD_H
