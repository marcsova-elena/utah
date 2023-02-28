#include "world.h"

World::World(int size) //vytvoř objekty
{
	worldSize = size;

	//shadery
	light_shader = new Shader("src/shaders/shading.vert","src/shaders/shading.frag");
	cubemap_shader = new Shader("src/shaders/cubemap.vert", "src/shaders/cubemap.frag");
	png_shader = new Shader("src/shaders/transparent.vert", "src/shaders/transparent.frag");
	portal_gate_shader = new Shader("src/shaders/shading.vert", "src/shaders/void_shader.frag");
	pyramid_shader = new Shader("src/shaders/shading.vert", "src/shaders/marble_shader.frag");
	metallic_shader = new Shader("src/shaders/shading.vert", "src/shaders/metallic_shader.frag");
	general_shader = new Shader("src/shaders/shading.vert", "src/shaders/general_shader.frag");
	parallax_box_shader = new Shader("src/shaders/shading.vert", "src/shaders/parallax_box_shader.frag");
	normal_box_shader = new Shader("src/shaders/shading.vert", "src/shaders/normal_box_shading.frag");
	opacity_shader = new Shader("src/shaders/shading.vert", "src/shaders/opacity_shader.frag");
	mono_shader = new Shader("src/shaders/shading.vert", "src/shaders/mono_shader.frag");

	sky_texture = new Cubemap("data/skybox/%d.jpg");

	brick_texture = new Texture("data/Tileable_Bricks_01_Diffuse.png");
	ground_texture = new Texture("data/Ground_Dirt_007_SD/Ground_Dirt_007_basecolor.jpg");
	ground_normal_texture = new Texture("data/Ground_Dirt_007_SD/Ground_Dirt_007_normal.jpg", GL_TEXTURE1);
	grass_texture = new Texture("data/grass.png", GL_TEXTURE0, GL_CLAMP_TO_EDGE);
	moss_texture = new Texture("data/Surface_Imperfection_001_SD/Surface_Imperfection_001_basecolor.jpg", GL_TEXTURE1);
	box_texture = new Texture("data/container2.png");
	boxMetal_texture = new Texture("data/container2_specular.png", GL_TEXTURE1);
	brick_normal_texture = new Texture("data/Tileable_Bricks_01_Normal.png", GL_TEXTURE2);

	depthBrick = new Texture("data/harshbricks-bl/harshbricks-albedo.png");
	depthBrick_normal = new Texture("data/harshbricks-bl/harshbricks-normal.png", GL_TEXTURE1);
	depthBrick_depth_map = new Texture("data/harshbricks-bl/harshbricks-height5-16.png", GL_TEXTURE2);

	flag_texture = new Texture("data/Fabric_polyester_003_SD/Fabric_polyester_003_basecolor.jpg");
	flag_opacity = new Texture("data/Fabric_polyester_003_SD/Fabric_polyester_003_opacity.jpg", GL_TEXTURE1);
	flag_normal = new Texture("data/Fabric_polyester_003_SD/Fabric_polyester_003_normal.jpg", GL_TEXTURE2);
	flag_depth_map = new Texture("data/Fabric_polyester_003_SD/Fabric_polyester_003_height.png", GL_TEXTURE3);

	wall_texture = new TexturePack("data/Concrete_Wall_008_SD/Concrete_Wall_008_basecolor.jpg", "data/Concrete_Wall_008_SD/Concrete_Wall_008_metallic.jpg", "data/Concrete_Wall_008_SD/Concrete_Wall_008_normal.jpg");
	tank_texture_light = new TexturePack("data/PaintedMetal006_2K-JPG/PaintedMetal006_2K_Color.jpg", "data/PaintedMetal006_2K-JPG/PaintedMetal006_2K_Metalness.jpg", "data/PaintedMetal006_2K-JPG/PaintedMetal006_2K_NormalGL.jpg");
	tank_texture_dark = new TexturePack("data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_Color.jpg", "data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_Metalness.jpg", "data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_NormalGL.jpg");
	pFrame_texture = new TexturePack("data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_basecolor.jpg", "data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_metallic.jpg", "data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_normal.jpg");
	metal_texture = new TexturePack("data/Metal_006_SD/Metal_006_basecolor.jpg", "data/Metal_006_SD/Metal_006_metallic.jpg", "data/Metal_006_SD/Metal_006_normal.jpg");

	cam = new Camera(0, 5, 0);
	hud = new Hud();
	player = new Player(POCETVLAJEK);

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

		flags[i] = new Flag(player);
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
	/* světlo */
	const int lightradius = 20;	//20
	if(staticLightSource)
		lightposition = glm::vec3(-worldSize, worldSize/2, -worldSize);
	else
		lightposition = glm::vec3(sin(angle/2) * lightradius, 10, cos(angle/2)* lightradius);
	angle += dt * 0.5;	//angle += dt * 6.28;

	/* skybox */
	glm::mat4 cam_view_bak = cam->view;	//zaloha pozice kamery
	cam->view = glm::mat4(glm::mat3(cam->view));	//zahod zmenu pozice kamery

	glDepthMask(GL_FALSE);	//vypnuti z-bufferu -> skybox nema vzdalenost
	cubemap_shader->use();

	sky_texture->bind();
	skybox->draw(cubemap_shader, cam);

	glDepthMask(GL_TRUE);	//zapnuti z-bufferu
	cam->view = cam_view_bak;

	/* grass */			//	PRUHLEDNY SHADER
	png_shader->use();
	png_shader->texture(grass_texture, "diffuse_map");
	png_shader->changeInt(worldSize - 4, "worldSize");
	grass->drawInstanced(png_shader, cam, POCETTRSU);

	/* pyramidy */	//PROCEDURALNI PYRAMIDY
	pyramid_shader->use();		//	MARBLE SHADER
	pyramid_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	pyramid_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	pyramid_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	pyramid_shader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	pyramid_shader->changeVec3({0.3, 0.3, 0.3},"light.diffuse");
	pyramid_shader->changeVec3({1, 1, 1},"light.specular");

	pyramid_shader->changeVec3(lightposition, "light.position");
	pyramid_shader->changeVec3(cam->position,"viewPos");

	for (int i = 0; i < POCETPYRAMID; i++)
		pyramid[i]->draw(pyramid_shader, cam);


	/* boxiky - 1. polovina je s parallax mappingem, 2. je s mechem */
	parallax_box_shader->use();		//	BRICK SHADER
	parallax_box_shader->changeVec3({0.4, 0.3, 0.035},"material.ambient");
	parallax_box_shader->changeVec3({0.4, 0.3, 0.035},"material.diffuse");
	parallax_box_shader->changeVec3({0.4, 0.3, 0.035},"material.specular");

	parallax_box_shader->changeVec3({0.5, 0.5, 0.5},"light.ambient");
	parallax_box_shader->changeVec3({0.2, 0.2, 0.2},"light.diffuse");
	parallax_box_shader->changeVec3({0.2, 0.2, 0.2},"light.specular");

	parallax_box_shader->changeVec3(lightposition,"light_position");
	parallax_box_shader->changeVec3(cam->position,"viewPos");

	/*parallax_box_shader->texture(moss_texture, "mosstex");
	parallax_box_shader->texture(brick_texture, "bricktex");
	parallax_box_shader->texture(brick_normal_texture, "normal_map");*/

	parallax_box_shader->texture(depthBrick, "bricktex");
	parallax_box_shader->texture(depthBrick_normal, "normal_map");
	parallax_box_shader->texture(depthBrick_depth_map, "depth_map");

	for (int i = 0; i < POCETBOXU / 2; i++)
	{
		//scalování cihel, aby byly ve stejným poměru
		parallax_box_shader->changeVec2({box[i]->scale.x/6, box[i]->scale.y/8}, "uv_resize");
		box[i]->draw(parallax_box_shader, cam);
	}

	normal_box_shader->use();		//	BRICK SHADER
	normal_box_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	normal_box_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	normal_box_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	normal_box_shader->changeVec3({0.7, 0.7, 0.7},"light.ambient");
	normal_box_shader->changeVec3({0.55, 0.55, 0.55},"light.diffuse");
	normal_box_shader->changeVec3({1, 1, 1},"light.specular");

	normal_box_shader->changeVec3(lightposition,"light_position");
	normal_box_shader->changeVec3(cam->position,"viewPos");

	normal_box_shader->texture(brick_texture, "bricktex");
	normal_box_shader->texture(moss_texture, "mosstex");
	normal_box_shader->texture(brick_normal_texture, "normal_map");

	for (int i = POCETBOXU / 2; i < POCETBOXU; i++)
	{
		//parallax_box_shader->changeVec2({box[i]->scale.x/8, box[i]->scale.y/8}, "uv_resize");
		box[i]->draw(normal_box_shader, cam);
	}

	/* light_shader = ground, borders, portals */		//	LIGHT SHADER - JEN STINY + NORMAL
	light_shader->use();
	light_shader->changeVec3({0.275, 0.853, 0.34},"material.ambient");
	light_shader->changeVec3({0.275, 0.853, 0.34},"material.diffuse");
	light_shader->changeVec3({0.275, 0.853, 0.34},"material.specular");

	light_shader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	light_shader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	light_shader->changeVec3({1, 1, 1},"light.specular");

	light_shader->changeVec3(lightposition,"light_position");
	light_shader->changeVec3(cam->position,"viewPos");

	/* ground */
	light_shader->texture(ground_texture, "texture_map");
	light_shader->texture(ground_normal_texture, "normal_map");
	light_shader->changeVec2({50,50}, "uv_resize"); //zmen uv souradnice zeme
	ground->draw(light_shader, cam);

	/* kovový věci - odlesk kovu (boxbox, tank, střely, okraj) */		//	BOX SHADER - TEXTURE + NORMAL SHADER
	metallic_shader->use();
	metallic_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	metallic_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	metallic_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	metallic_shader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	metallic_shader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	metallic_shader->changeVec3({10, 10, 10},"light.specular");

	metallic_shader->changeVec3(lightposition,"light.position");
	metallic_shader->changeVec3(cam->position,"viewPos");

	/* boxbox */
	metallic_shader->texture(box_texture, "texture_map");
	metallic_shader->texture(boxMetal_texture, "metal_map");
	metallic_shader->changeVec2({1, 1},"uv_resize");
	boxbox->draw(metallic_shader, cam);

	/* vlajky - CLOTH*/		/*OPACITY SHADER*/
	opacity_shader->use();

	opacity_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	opacity_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	opacity_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	opacity_shader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	opacity_shader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	opacity_shader->changeVec3({1, 1, 1},"light.specular");

	opacity_shader->changeVec3(lightposition,"light_position");
	opacity_shader->changeVec3(cam->position,"viewPos");

	opacity_shader->texture(flag_texture, "texture_map");
	opacity_shader->texture(flag_normal, "normal_map");
	opacity_shader->texture(flag_opacity, "opacity_map");
	opacity_shader->texture(flag_depth_map, "depth_map");

	opacity_shader->changeVec2({0.1, 0.1},"uv_resize");

	for(int i = 0;i < POCETVLAJEK;i++)
	{
		flags[i]->flag_cloth->draw(opacity_shader, cam);
		//flags[i]->hitbox->draw(metallic_shader, cam);
	}

	/* borders */			//	TEXTURE + NORMAL + SPECULAR SHADER
	general_shader->use();
	general_shader->changeVec3({0.937, 0.729, 0.035},"material.ambient");
	general_shader->changeVec3({0.937, 0.729, 0.035},"material.diffuse");
	general_shader->changeVec3({0.937, 0.729, 0.035},"material.specular");

	general_shader->changeVec3({0.75, 0.75, 0.75},"light.ambient");
	general_shader->changeVec3({0.5, 0.5, 0.5},"light.diffuse");
	general_shader->changeVec3({1, 1, 1},"light.specular");

	general_shader->changeVec3(lightposition,"light_position");
	general_shader->changeVec3(cam->position,"viewPos");

	general_shader->texture(wall_texture);
	general_shader->changeVec2({50, 1}, "uv_resize"); //zmen uv souradnice okraju
	for (int i = 0; i < 4; i++)
	{
		borders[i]->draw(general_shader, cam);
		general_shader->changeMat4(borders[i]->getMatrix(), "model");
	}

	/* tank světlej x tmavej */
	general_shader->texture(tank_texture_light);
//	general_shader->texture(tank_texture_dark);
	general_shader->changeVec2({1, 1}, "uv_resize");
	player->draw(general_shader, cam);

	/* střely */
	for(auto s = player->shots.begin();s != player->shots.end();s++)
	{
		(*s)->projectile->draw(general_shader, cam);
	}

	/* vlajky - flag pole a kulicka nahore */
	general_shader->texture(metal_texture);
	for(int i = 0;i < POCETVLAJEK;i++)
	{
		flags[i]->flag_pole->draw(general_shader, cam);
		//flags[i]->flag_sphere->draw(general_shader, cam);
		//flags[i]->hitbox->draw(metallic_shader, cam);
	}
	/* portaly */	/* MUSI SE KRESLIT POSLEDNI */
	general_shader->texture(pFrame_texture);

	for(int i = 0;i < POCETPORTALU;i++)
	{
		portals[i]->portal_frame->draw(general_shader, cam);
	}
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	for(int i = 0; i < POCETPORTALU; i++)
	{
		portal_gate_shader->use();		// PORTAL GATE SHADER AKTIVOVAN!!!!!!
		portal_gate_shader->changeFloat(angle, "angle");
		portal_gate_shader->changeInt(i, "num");
		portals[i]->portal_gate->draw(portal_gate_shader, cam);
	}
	glDisable(GL_BLEND);
}

/* minimapa */
void World::drawHud()
{
	/* kresli objekty jen pomocí čar */
	glLineWidth(1);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);


	mono_shader->use();
	mono_shader->changeVec3({1.0, 1.0, 1.0}, "color"); /* barva většiny věci je bílá */

	/* kresli objekty - aréna, pyramidy, boxy, vlajky, portály, tanky, střely */
	for (int i = 0; i < 4; i++)
		borders[i]->draw(mono_shader, hud);

	for (int i = 0; i < POCETPYRAMID; i++)
		pyramid[i]->draw(mono_shader, hud);

	for (int i = 0; i < POCETBOXU; i++)
		box[i]->draw(mono_shader, hud);

	boxbox->draw(mono_shader, hud);

	for(int i = 0; i < POCETVLAJEK; i++)
	{
		flags[i]->flag_cloth->draw(mono_shader, hud);
		//flags[i]->flag_pole->draw(mono_shader, hud);
		//flags[i]->flag_sphere->draw(mono_shader, hud);
	}

	for(int i = 0;i < POCETPORTALU;i++)
		portals[i]->portal_gate->draw(mono_shader, hud);

	/* tank a střely kresli zeleně */
	mono_shader->changeVec3({0.0, 1.0, 0.0}, "color");

	player->draw(mono_shader, hud);

	for(auto s = player->shots.begin();s != player->shots.end();s++)
	{
		(*s)->projectile->draw(mono_shader, hud);
	}

	/* přepni zpátky na normální kreslení */
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void World::update(double delta)
{
	hud->update();

	/* update camera */
	if(cam->freecam)
	{
		cam->cameraUpdate(delta);
	}

	/* tank/player movement */
	else
	{

		player->movement(delta, cam, POCETBOXU, POCETPYRAMID, POCETPORTALU, POCETVLAJEK, box, pyramid, flags, borders, portals, boxbox, worldSize);
		player->bulletMovement(delta, POCETBOXU, POCETPYRAMID, POCETPORTALU, box, pyramid, borders, portals, worldSize);
	}

	/*	cloth simulation vlajek	*/
	for(int i = 0;i < POCETVLAJEK;i++)
	{
		flags[i]->flag_cloth->update();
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
	delete hud;
	delete grass;

	delete sky_texture;
	delete ground_texture;
	delete wall_texture;
	delete brick_texture;
	delete moss_texture;
	delete box_texture;
	delete boxMetal_texture;
	delete grass_texture;
	delete tank_texture_light;
	delete tank_texture_dark;
	delete pFrame_texture;
	delete brick_normal_texture;
	delete metal_texture;
	delete ground_normal_texture;
	delete flag_normal;
	delete flag_texture;
	delete flag_opacity;
	delete flag_depth_map;
	delete depthBrick;
	delete depthBrick_normal;
	delete depthBrick_depth_map;

	delete light_shader;
	delete cubemap_shader;
	delete png_shader;
	delete portal_gate_shader;
	delete pyramid_shader;
	delete metallic_shader;
	delete normal_box_shader;
	delete general_shader;
	delete parallax_box_shader;
	delete opacity_shader;
	delete mono_shader;

	delete player;
}
