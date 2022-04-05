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

//#define POCETBOXU 50
//#define POCETPYRAMID 20
//#define POCETTRAVYVTRSU 10
//#define POCETTRSU 200
#define POCETBOXU 0
#define POCETPYRAMID 200
#define POCETTRAVYVTRSU 0
#define POCETTRSU 0

class World
{
public:

	Quad *ground;
	Quad *borders[4];

	Quad *grass[POCETTRSU][POCETTRAVYVTRSU];

	Box *box[POCETBOXU];
	Pyramid *pyramid[POCETPYRAMID];

	Box* skybox;

	Camera* cam;

	Cubemap* sky_texture;
	Texture* ground_texture;
	Texture* wall_texture;
	Texture* brick_texture;
	Texture* border_texture;
	Texture* grass_texture;

	Shader* lightShader;
	Shader* cubemap_shader;
	Shader* png_shader;

	Player* player;
	int worldSize;

	World(int size);
	~World();

	void draw();
	void update(double delta);
};

#endif // WORLD_H
