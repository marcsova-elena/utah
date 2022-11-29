#include "world.h"

World::World(int size) //vytvoř objekty
{
	worldSize = size;

	//shadery
	lightShader = new Shader("src/shaders/shading.vert","src/shaders/shading.frag");
	normal_light_shader = new Shader("src/shaders/shading.vert", "src/shaders/normal_shading.frag");
	cubemap_shader = new Shader("src/shaders/cubemap.vert", "src/shaders/cubemap.frag");
	png_shader = new Shader("src/shaders/transparent.vert", "src/shaders/transparent.frag");
	portal_gate_shader = new Shader("src/shaders/shading.vert", "src/shaders/voidShader.frag");
	pyramid_shader = new Shader("src/shaders/shading.vert", "src/shaders/marbleShader.frag");
	moss_shader = new Shader("src/shaders/shading.vert", "src/shaders/mossShader.frag");
	box_shader = new Shader("src/shaders/shading.vert", "src/shaders/boxShader.frag");

	border_texture = new Texture("data/borders.jpe");
	brick_texture = new Texture("data/Tileable_Bricks_01_Diffuse.png");
	ground_texture = new Texture("data/Ground_Dirt_007_SD/Ground_Dirt_007_basecolor.jpg");
	wall_texture = new Texture("data/Concrete_Wall_008_SD/Concrete_Wall_008_basecolor.jpg");
	wallMetal_texture = new Texture("data/Concrete_Wall_008_SD/Concrete_Wall_008_metallic.jpg", GL_TEXTURE1);
	grass_texture = new Texture("data/grass.png", GL_TEXTURE0, GL_CLAMP_TO_EDGE);
	tank_texture_light = new Texture("data/PaintedMetal006_2K-JPG/PaintedMetal006_2K_Color.jpg");
	tank_texture_light_metal = new Texture("data/PaintedMetal006_2K-JPG/PaintedMetal006_2K_Metalness.jpg", GL_TEXTURE1);
	tank_texture_dark = new Texture("data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_Color.jpg");
	tank_texture_dark_metal = new Texture("data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_Metalness.jpg", GL_TEXTURE1);
	pFrame_texture = new Texture("data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_basecolor.jpg");
	moss_texture = new Texture("data/Surface_Imperfection_001_SD/Surface_Imperfection_001_basecolor.jpg", GL_TEXTURE1);
	box_texture = new Texture("data/container2.png");
	boxMetal_texture = new Texture("data/container2_specular.png", GL_TEXTURE1);
	normal_light_texture = new Texture("data/Tileable_Bricks_01_Normal.png", GL_TEXTURE2);

	sky_texture = new Cubemap("data/skybox/%d.jpg");

	cam = new Camera(0, 5, 0);
	player = new Player();

	/* arena */
	ground = new Quad();
	ground->setPosition(0, 0, 0);
	ground->rotate(90, false, true, false);
	ground->setScale(worldSize, worldSize, 1);

	for (int i = 0; i < 4; i++)
	{
		borders[i] = new Quad();
		borders[i]->setScale(worldSize, 10, worldSize);
		if (i < 2)
		{
			borders[i]->rotate(90, false, false, true);
			borders[i]->setPosition(worldSize * pow(-1, i), 10, 0);
		}
		else
			borders[i]->setPosition(0, 10, worldSize * pow(-1, i));
	}

	//tráva
	grass = new Quad();

	//skybox
	skybox = new Box();


	emptyDistance = 50; //prostor ve středu světa, kde se negenerujou objekty (boxy, pyramidy, portály)

	/* vytvoř budovy (boxy) */
	for (int i = 0; i < POCETBOXU; i++)
	{
		int height = rand() % 3 * 5 + 8;	//min byl 10
		int radius = (rand() % 10) + 10; //velikost objektu (pouze souřadnice x a z)
		int worldSizeRad = worldSize - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
		int positionX = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);
		int positionZ = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);

		box[i] = new Box();
		box[i]->setScale(radius, height, radius)->setPosition(positionX, height, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 360;
			box[i]->rotate(float(angle), false, false, true);
		}
	}

	/* vytvoř pyramidy */
	for (int i = 0; i < POCETPYRAMID; i++)
	{
		int radius = (rand() % 10) + 10; //velikost objektu
		int worldSizeRad = worldSize - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
		int positionX = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);
		int positionZ = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);

		pyramid[i] = new Pyramid();
		pyramid[i]->setScale(radius)->setPosition(positionX, radius, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 360;
			pyramid[i]->rotate(float(angle), false, false, true);
		}
	}

	/* vytvor portaly */
	for (int i = 0; i < POCETPORTALU; i++)
	{
		int radius = 8; //velikost objektu	//8
		int worldSizeRad = worldSize - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
		int positionX = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);
		int positionZ = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);

		portals[i] = new Teleport(radius);
		portals[i]->setPosition(positionX, 0, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 180;
			portals[i]->rotate(float(angle), false, false, true);
		}
	}
	/* vytvor vlajky */
	for(int i = 0;i < POCETVLAJEK; i++)
	{
		int worldSizeRad = worldSize - sqrt(2); //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
		int positionX = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);
		int positionZ = (rand() % (worldSizeRad - emptyDistance) + emptyDistance) * pow(-1, rand() % 2);

		flags[i] = new Flag();
		flags[i]->setPosition(positionX, 0, positionZ);

		//nahodne otoceni nekterych kostek
		int rotateChance = rand() % 10;
		if(rotateChance > 2)
		{
			int angle = rand() % 180;
			portals[i]->rotate(float(angle), false, false, true);
		}
	}
	//flags[0]->setPosition(0, 0, 0);

	/* parovani portalu */
	for(int i = 0; i < POCETPORTALU; i += 2)
	{
		portals[i]->connectedPortal = portals[i + 1];
		portals[i+1]->connectedPortal = portals[i];
	}


	//boxbox
	boxbox = new Box();
	boxbox->setScale(10); //10
	boxbox->setPosition(50, boxbox->scale.y, 0);

}

void World::draw(double dt)
{
	angle += dt * 2;	//angle += dt * 6.28;

	/* skybox */
	glm::mat4 cam_view_bak = cam->view;	//zaloha pozice kamery
	cam->view = glm::mat4(glm::mat3(cam->view));	//zahod zmenu pozice kamery

	glDepthMask(GL_FALSE);	//vypnuti z-bufferu -> skybox nema vzdalenost
	cubemap_shader->use();

	sky_texture->bind();
	skybox->draw(cubemap_shader, cam);

	glDepthMask(GL_TRUE);	//zapnuti z-bufferu
	cam->view = cam_view_bak;

	/* grass */
	png_shader->use();
	png_shader->texture(grass_texture, "diffuse_map");
	png_shader->changeInt(worldSize - 4, "worldSize");
	grass->drawInstanced(png_shader, cam, POCETTRSU);

	/* pyramidy */
	pyramid_shader->use();
	pyramid_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	pyramid_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	pyramid_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	pyramid_shader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	pyramid_shader->changeVec3({0.3, 0.3, 0.3},"light.diffuse");
	pyramid_shader->changeVec3({1, 1, 1},"light.specular");

	pyramid_shader->changeVec3(glm::vec3(-worldSize, worldSize/2, -worldSize),"light.position");
	pyramid_shader->changeVec3(cam->position,"viewPos");

	for (int i = 0; i < POCETPYRAMID; i++)
	{
		pyramid[i]->draw(pyramid_shader, cam);
	}

	/* boxy (s mechem) */
	/*moss_shader->use();
	moss_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	moss_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	moss_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	moss_shader->changeVec3({0.7, 0.7, 0.7},"light.ambient");
	moss_shader->changeVec3({0.4, 0.4, 0.4},"light.diffuse");
	moss_shader->changeVec3({1, 1, 1},"light.specular");

	moss_shader->changeVec3(glm::vec3(-worldSize, worldSize/2, -worldSize),"light.position");
	moss_shader->changeVec3(cam->position,"viewPos");

	moss_shader->texture(brick_texture, "bricktex");
	moss_shader->texture(moss_texture, "mosstex");

	for (int i = 0; i < POCETBOXU; i++)
	{
		box[i]->draw(moss_shader, cam);
	}*/

	normal_light_shader->use();
	normal_light_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	normal_light_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	normal_light_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	normal_light_shader->changeVec3({0.7, 0.7, 0.7},"light.ambient");
	normal_light_shader->changeVec3({0.4, 0.4, 0.4},"light.diffuse");
	normal_light_shader->changeVec3({1, 1, 1},"light.specular");

	normal_light_shader->changeVec3(glm::vec3(-worldSize, worldSize/2, -worldSize),"light.position");
	normal_light_shader->changeVec3(cam->position,"viewPos");

	normal_light_shader->texture(brick_texture, "bricktex");
	normal_light_shader->texture(moss_texture, "mosstex");
	normal_light_shader->texture(normal_light_texture, "normal_map");

	for (int i = 0; i < POCETBOXU; i++)
	{
		box[i]->draw(normal_light_shader, cam);
	}


	/* lightshader = ground, borders, portals */
	lightShader->use();
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	lightShader->changeVec3({0.275, 0.853, 0.34},"material.specular");

	lightShader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	lightShader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	lightShader->changeVec3({1, 1, 1},"light.specular");

	lightShader->changeVec3(glm::vec3(-worldSize, worldSize/2, -worldSize),"light.position");
	lightShader->changeVec3(cam->position,"viewPos");

	/* ground */
	lightShader->texture(ground_texture, "texture_map");
	lightShader->changeVec2({20,20},"uv_resize"); //zmen uv souradnice zeme
	ground->draw(lightShader, cam);

	/* kovový věci - odlesk kovu (boxbox, tank, střely, okraj) */
	box_shader->use();
	box_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	box_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	box_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	box_shader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	box_shader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	box_shader->changeVec3({10, 10, 10},"light.specular");

	box_shader->changeVec3(glm::vec3(-worldSize, worldSize/2, -worldSize),"light.position");
	box_shader->changeVec3(cam->position,"viewPos");

	/* boxbox */
	box_shader->texture(box_texture, "texture_map");
	box_shader->texture(boxMetal_texture, "metal_map");
	box_shader->changeVec2({1, 1},"uv_resize");
	boxbox->draw(box_shader, cam);

	/* tank světlej x tmavej */
	box_shader->texture(tank_texture_light, "texture_map");
	box_shader->texture(tank_texture_light_metal, "metal_map");
//	box_shader->texture(tank_texture_dark, "texture_map");
//	box_shader->texture(tank_texture_dark_metal, "metal_map");
	box_shader->changeVec2({1, 1},"uv_resize");
	player->draw(box_shader, cam);

	/* vlajky */
	for(int i = 0;i < POCETVLAJEK;i++)
	{
		flags[i]->flag_pole->draw(box_shader, cam);
		flags[i]->flag_cloth->draw(box_shader, cam);
		flags[i]->flag_sphere->draw(box_shader, cam);
		//flags[i]->hitbox->draw(box_shader, cam);
	}

	/* střely */
	for(auto s = player->shots.begin();s != player->shots.end();s++)
	{
		(*s)->projectile->draw(box_shader, cam);
	}

	/* borders */
	box_shader->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	box_shader->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	box_shader->changeVec3({0.275, 0.853, 0.34},"material.specular");

	box_shader->texture(wall_texture, "texture_map");
	box_shader->texture(wallMetal_texture, "metal_map");
	box_shader->changeVec2({50, 1}, "uv_resize"); //zmen uv souradnice okraju
	for (int i = 0; i < 4; i++)
	{
		borders[i]->draw(box_shader, cam);
		box_shader->changeMat4(borders[i]->getMatrix(), "model");
	}

	/* portaly */
	lightShader->texture(pFrame_texture, "texture_map");
	lightShader->changeVec2({1, 1},"uv_resize");
	for(int i = 0;i < POCETPORTALU;i++)
	{
		portals[i]->portal_frame->draw(lightShader, cam);
	}
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	for(int i = 0;i < POCETPORTALU;i++)
	{
		portal_gate_shader->use();
		portal_gate_shader->changeFloat(angle, "angle");
		portal_gate_shader->changeInt(i, "num");
		portals[i]->portal_gate->draw(portal_gate_shader, cam);
	}
	glDisable(GL_BLEND);
}

void World::update(double delta)
{
	/* update camera */
	if(cam->freecam)
		cam->cameraUpdate(delta);
	/* tank/player movement */
	else
	{
		player->movement(delta, cam, POCETBOXU, POCETPYRAMID, POCETPORTALU, POCETVLAJEK, box, pyramid, flags, borders, portals, boxbox, worldSize);
		player->bulletMovement(delta, POCETBOXU, POCETPYRAMID, POCETPORTALU, box, pyramid, portals, worldSize);
	}
}

World::~World()
{
	for(auto i : box)	delete i;
	for(auto i : pyramid)	delete i;
	for(auto i : borders)	delete i;
	for(auto i : portals)	delete i;
	for(auto i : flags)	delete i;

	delete boxbox;

	delete skybox;
	delete ground;
	delete cam;

	delete sky_texture;
	delete ground_texture;
	delete wall_texture;
	delete wallMetal_texture;
	delete brick_texture;
	delete border_texture;
	delete moss_texture;
	delete box_texture;
	delete boxMetal_texture;
	delete grass_texture;
	delete tank_texture_light;
	delete tank_texture_dark;
	delete tank_texture_light_metal;
	delete tank_texture_dark_metal;
	delete pFrame_texture;
	delete normal_light_texture;


	delete lightShader;
	delete cubemap_shader;
	delete png_shader;
	delete portal_gate_shader;
	delete pyramid_shader;
	delete moss_shader;
	delete box_shader;
	delete normal_light_shader;

	delete player;
}
