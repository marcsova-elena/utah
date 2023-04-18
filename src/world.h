#ifndef WORLD_H
#define WORLD_H

#include <unordered_map>
#include <string>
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
	Quad ponds;

	Quad *grass;
	Quad *lake;

	Box *box[POCETBOXU];
	Pyramid *pyramid[POCETPYRAMID];
	Teleport *portals[POCETPORTALU];
	Flag* flags[POCETVLAJEK];

	Box* skybox;

	Box* boxbox;

	std::unordered_map<std::string, BaseTexture*> textures;
	std::unordered_map<std::string, Shader*> shaders;

	glm::vec3 lightposition;

	Camera* cam;
	Hud* hud;

	ObjLoader* kamarádŽertoň;

	Cubemap* sky_texture;
	Player* player;

	Texture* shrekHead_texture;
	Texture* shrekBody_texture;
	ObjLoader* shrek;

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
