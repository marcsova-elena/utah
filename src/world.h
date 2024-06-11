#ifndef WORLD_H
#define WORLD_H
#include "pyramid.h"
#include "shader.h"
#include "camera.h"	//<glm/glm.hpp> //<glm/ext.hpp>
#include "quad.h"
#include "texture.h"
#include "cubemap.h"
#include "player.h"	//box.h group.h
#include "enemy.h"
#include "objloader.h"
#include "teleport.h"
#include "flag.h"
#include "hud.h"
#include "framebuffer.h"
#include <string.h>

#define POCETBOXU 500	//50
#define POCETPYRAMID 20
#define POCETTRSU 85000
#define POCETPORTALU 12
#define POCETVLAJEK 50

class World
{
public:

	bool staticLightSource = true;
	bool noSpawnBuildings = true;	//if true, makes a rectangle around spawn without any buildings
	bool independentNoSpawn = false;	//nospwnbldings, but independent on world size
	glm::vec2 noSpawn = {50, 50};	//set empty distance

	/* informace o svete ve stringu*/
	std::string mapInfo;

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

    enum Buildings {BOX, PYRAMID};
	int POCET_BOXU;
	int POCET_PYRAMID;

	/*IBL*/
	Framebuffer* brdf_buffer;

	Cubemap* sky_texture, *prefilterMap, *irradianceMap;

	Texture* box_texture;
	Texture* boxMetal_texture;
	Texture* grass_texture;

	TexturePack* wall_texture;
	TexturePack* pFrame_texture;
	TexturePack* metal_texture;
	TexturePack* flagCloth_texture;
	TexturePack* ground_texture;
	TexturePack* brick_texture;
	TexturePack* pebble_texture;
	TexturePack* groundWet_texture;

	Shader* pbr_shader;	//physically based rendering
	Shader* cubemap_shader;		//shader na cubemapy
	Shader* portal_gate_shader;		//voidShader, pro portaly
	Shader* pyramid_shader;	//light_shader + proceduralne generovany mramor
	Shader* metallic_shader;		//pro box uprostred, texture + specular
	Shader* png_shader;	//tráva
	Shader* mono_shader; //růžová střela rozmazaná
	Shader* hud_shader; //hud - minimapa
	Shader* simplex_shader; //jezirka

	Player* player;
	std::vector<Enemy*> enemies;

	/* Objekty z blenderu */
	ObjLoader* shrek;
	TexturePack* shrekHead_texture;
	TexturePack* shrekBody_texture;

	ObjLoader* kamarádŽertoň;
	TexturePack* žertoňovaTextura;


	glm::vec2 worldSize;	//velikost sveta
	glm::vec2 emptyDistance;	//místo ve středu světa, kde se negeneruji objekty
	float angle = 0;

	World(int size_x, int size_y, bool connected);
	~World();

	void draw(double dt, bool drawGround = true);
	void drawHud();
	void update(double delta);
	void drawOnlyGround();
    void parseWorldInfo(const char *worldInfo, int lenght);
    void createBuildings(const char *info, int type, int &n, int num, int lenght);
};

#endif // WORLD_H
