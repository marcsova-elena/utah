#include "world.h"

World::World(int size) //vytvoř objekty
{
	worldSize = size;

	//shadery
	pbr_shader = new Shader("src/shaders/pbr.vert", "src/shaders/pbr.frag");
	cubemap_shader = new Shader("src/shaders/cubemap.vert", "src/shaders/cubemap.frag");
	png_shader = new Shader("src/shaders/transparent.vert", "src/shaders/transparent.frag");
	portal_gate_shader = new Shader("src/shaders/shading.vert", "src/shaders/void_shader.frag");
	pyramid_shader = new Shader("src/shaders/shading.vert", "src/shaders/marble_shader.frag");
	metallic_shader = new Shader("src/shaders/shading.vert", "src/shaders/metallic_shader.frag");
	mono_shader = new Shader("src/shaders/shading.vert", "src/shaders/mono_shader.frag");
	hud_shader = new Shader("src/shaders/shading.vert", "src/shaders/hud_shader.frag");
	simplex_shader = new Shader("src/shaders/shading.vert", "src/shaders/simplex_shader.frag");

	sky_texture = new Cubemap("data/skybox/%d.jpg");

	grass_texture = new Texture("data/grass.png", GL_TEXTURE0, GL_CLAMP_TO_EDGE);
	box_texture = new Texture("data/container2.png");
	boxMetal_texture = new Texture("data/container2_specular.png", GL_TEXTURE1);


	wall_texture = new TexturePack("data/Concrete_Wall_008_SD/Concrete_Wall_008_basecolor.jpg", "data/Concrete_Wall_008_SD/Concrete_Wall_008_normal.jpg",
								   "data/Concrete_Wall_008_SD/Concrete_Wall_008_metallic.jpg", "data/Concrete_Wall_008_SD/Concrete_Wall_008_roughness.jpg",
								   "data/Concrete_Wall_008_SD/Concrete_Wall_008_ambientOcclusion.jpg", "data/white.jpg",
								   "data/Concrete_Wall_008_SD/Concrete_Wall_008_height.png");
	tank_texture_light = new TexturePack("data/Metal_006_SD/Metal_006_basecolor.jpg", "data/Metal_006_SD/Metal_006_normal.jpg", "data/Metal_006_SD/Metal_006_metallic.jpg",
										 "data/Metal_006_SD/Metal_006_roughness.jpg", "data/Metal_006_SD/Metal_006_ambientOcclusion.jpg", "data/white.jpg",
										 "data/Metal_006_SD/Metal_006_height.png");
	//tank_texture_dark = new TexturePack("data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_Color.jpg", "data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_Metalness.jpg", "data/PaintedMetal007_2K-JPG/PaintedMetal007_2K_NormalGL.jpg");
	pFrame_texture = new TexturePack("data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_basecolor.jpg", "data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_normal.jpg",
									 "data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_metallic.jpg", "data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_roughness.jpg",
									 "data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_ambientOcclusion.jpg", "data/Metal_Hammered_002_SD/white.jpg",
									 "data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_height.png");
	metal_texture = new TexturePack("data/Metal_006_SD/Metal_006_basecolor.jpg", "data/Metal_006_SD/Metal_006_normal.jpg", "data/Metal_006_SD/Metal_006_metallic.jpg",
									"data/Metal_006_SD/Metal_006_roughness.jpg", "data/Metal_006_SD/Metal_006_ambientOcclusion.jpg", "data/white.jpg",
									"data/Metal_006_SD/Metal_006_height.png");
	flagCloth_texture = new TexturePack("data/Fabric_polyester_003_SD/Fabric_polyester_003_basecolor.jpg", "data/Fabric_polyester_003_SD/Fabric_polyester_003_normal.jpg",
										"data/Fabric_polyester_003_SD/black.jpg", "data/Fabric_polyester_003_SD/Fabric_polyester_003_roughness.jpg",
										"data/Fabric_polyester_003_SD/Fabric_polyester_003_ambientOcclusion.jpg", "data/Fabric_polyester_003_SD/Fabric_polyester_003_opacity.jpg",
										"data/Fabric_polyester_003_SD/Fabric_polyester_003_height.png");
	ground_texture = new TexturePack("data/Ground_Dirt_007_SD/Ground_Dirt_007_basecolor.jpg", "data/Ground_Dirt_007_SD/Ground_Dirt_007_normal.jpg",
									 "data/black.jpg", "data/Ground_Dirt_007_SD/Ground_Dirt_007_roughness.jpg",
									 "data/Ground_Dirt_007_SD/Ground_Dirt_007_ambientOcclusion.jpg", "data/white.jpg",
									 "data/Ground_Dirt_007_SD/Ground_Dirt_007_height.png");

	groundWet_texture = new TexturePack("data/Ground_Wet_002_SD/Ground_Wet_002_basecolor.jpg", "data/Ground_Wet_002_SD/Ground_Wet_002_normal.jpg",
									 "data/Ground_Wet_002_SD/Ground_Wet_002_mask.jpg", "data/Ground_Wet_002_SD/Ground_Wet_002_roughness.jpg",
									 "data/Ground_Wet_002_SD/Ground_Wet_002_ambientOcclusion.jpg", "data/white.jpg",
									 "data/Ground_Wet_002_SD/Ground_Wet_002_height.png");

	brick_texture = new TexturePack("data/harshbricks-bl/harshbricks-albedo.png", "data/harshbricks-bl/harshbricks-normal.png",
									"data/harshbricks-bl/harshbricks-metalness.png", "data/harshbricks-bl/harshbricks-roughness.png",
									"data/harshbricks-bl/harshbricks-ao2.png", "data/white.jpg",
									"data/harshbricks-bl/harshbricks-height5-16.png");
	pebble_texture = new TexturePack("data/Pebbles/Pebbles_026_basecolor.jpg", "data/Pebbles/Pebbles_026_normal.jpg",
									 "data/black.jpg", "data/Pebbles/Pebbles_026_roughness.jpg",
									 "data/Pebbles/Pebbles_026_ambientOcclusion.jpg", "data/white.jpg",
									 "data/Pebbles/Pebbles_026_height.png");

	/* objloader kraviny */
	žertoňovaTextura = new TexturePack("data/blender/Tux/tuxpenguin_v2_Material.001_BaseColor.png",
									   "data/blender/Tux/tuxpenguin_v2_Material.001_Normal.png",
									   "data/blender/Tux/tuxpenguin_v2_Material.001_Metallic.png",
									   "data/blender/Tux/tuxpenguin_v2_Material.001_Roughness.png",
									   "data/white.jpg",
									   "data/white.jpg",
									   "data/blender/Tux/tuxpenguin_v2_Material.001_Height.png");

	shrekHead_texture = new TexturePack("data/blender/shrek/textures/ShrekHead_Col.png",
										"data/blender/shrek/textures/ShrekHead_Nrm.png",
										"data/black.jpg",
										"data/white.jpg",
										"data/white.jpg",
										"data/white.jpg",
										"data/white.jpg");

	shrekBody_texture = new TexturePack("data/blender/shrek/textures/ShrekBody_Col.png",
										"data/blender/shrek/textures/ShrekBody_Nrm.png",
										"data/black.jpg",
										"data/white.jpg",
										"data/white.jpg",
										"data/white.jpg",
										"data/black.jpg");

	kamarádŽertoň = new ObjLoader("data/blender/Tux/tuxpenguin_v2.obj");
	kamarádŽertoň->setPosition(worldSize > 50 ? 30 : 10, 20, 0); //kresli tucnaka na boxbox
	kamarádŽertoň->setScale(10.0);
	kamarádŽertoň->shapes[0]->preRender([this](Shader* shader){
		shader->texture(žertoňovaTextura);
	});

	shrek = new ObjLoader("data/blender/shrek/source/Shrek 2_0.obj");
	shrek->setPosition(-15, 0, 0);
	shrek->setScale(1/4.0);
	shrek->shapes[2]->preRender([this](Shader* shader){
		shader->texture(shrekHead_texture);
	});
	shrek->shapes[3]->preRender([this](Shader* shader){
		shader->texture(shrekBody_texture);
	});

	cam = new Camera(0, 5, 0);
	hud = new Hud();
	player = new Player(POCETVLAJEK);

	/* arena */
	lake = new Quad();
	lake->setPosition(0, 0, 0);
	lake->rotate(90, false, true, false);
	lake->setScale(worldSize, worldSize, 1);

	ground = new Quad();
	ground->setPosition(0, 0, 0);
	ground->rotate(-90, false, true, false);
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


	emptyDistance = worldSize / 10; //prostor ve středu světa, kde se negenerujou objekty (boxy, pyramidy, portály)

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

		portals[i] = new Teleport(radius, i);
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

	/* parovani portalu */
	for(int i = 0; i < POCETPORTALU; i += 2)
	{
		portals[i]->connectedPortal = portals[i + 1];
		portals[i+1]->connectedPortal = portals[i];
	}


	//boxbox
	boxbox = new Box();
	boxbox->setScale(10); //10
	boxbox->setPosition(worldSize > 50 ? 30 : 10, boxbox->scale.y, 0); //at' se to nespawnuje někde v háji

}

void World::draw(double dt, bool drawGround)
{
	/* světlo */
	const int lightradius = 20;	//20
	if(staticLightSource)
		lightposition = glm::vec3(-worldSize, worldSize/2, -worldSize);	//worldSize/2
	else
		lightposition = glm::vec3(sin(angle/2) * lightradius, 10, cos(angle/2)* lightradius);

	lightposition = {0, 75, 0};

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
	pyramid_shader->changeVec3(lightposition, "light.position");
	pyramid_shader->changeVec3(cam->position, "viewPos");

	for (int i = 0; i < POCETPYRAMID; i++)
		pyramid[i]->draw(pyramid_shader, cam);



	/* --------------------	PBR SHADER - Physically Based Rendering	-------------------- */

	/* ground */
	pbr_shader->use();

	pbr_shader->changeBool(false, "discardEdges"); //kresli okraje, ať nevzniká díra na konci arény
	pbr_shader->changeBool(true, "doParallaxMap");
	pbr_shader->changeVec3(lightposition, "lightPositions");
	pbr_shader->changeVec3({255, 255, 255}, "lightColors");
	pbr_shader->changeVec2({50,50}, "uv_repeat"); //zmen uv souradnice zeme
	pbr_shader->changeVec3(cam->position, "viewPos");

	pbr_shader->texture(ground_texture);
	//pbr_shader->texture(groundWet_texture);	//pro fajnšmekry

	if(drawGround)
		ground->draw(pbr_shader, cam);

	/* borders */

	pbr_shader->changeVec3(lightposition, "lightPositions[0]");	//hlavni pozice svetla - slunicko je 0
	pbr_shader->changeVec3({1000, 1000, 1000}, "lightColors[0]");	//barva slunicka

	/* IBL */
	pbr_shader->texture(prefilterMap, "prefilterMap");
	pbr_shader->texture(irradianceMap, "irradianceMap");

	pbr_shader->texture(brdf_buffer->textures[0], "brdfLUT");

	//osvetleni od strel
	int count = 0;
	if(player->shots.size())
		for(auto s = player->shots.begin();s != player->shots.end();s++)
		{
			count++;
			(*s)->lightShader(pbr_shader, count);
		}
	pbr_shader->changeInt(player->shots.size() + 1, "numOfLights");

	pbr_shader->changeVec3(cam->position, "viewPos");
	pbr_shader->texture(wall_texture);	//stena

	pbr_shader->changeVec2({50, 1}, "uv_repeat"); //zmen uv souradnice okraju
	for (int i = 0; i < 4; i++)
	{
		borders[i]->draw(pbr_shader, cam);
		pbr_shader->changeMat4(borders[i]->getMatrix(), "model");
	}

	/* tank světlej x tmavej */
	pbr_shader->texture(tank_texture_light);
//	pbr_shader->texture(tank_texture_dark);
	pbr_shader->changeVec2({1, 1}, "uv_repeat");
	player->draw(pbr_shader, cam);

	/* vlajky - flag pole a kulicka nahore */
	pbr_shader->texture(metal_texture);
	for(int i = 0;i < POCETVLAJEK;i++)
	{
		if(player->superPower != NEVIDITELNOST || i != player->flagNum)	//vlajka se nekreslí pokud je hráč neviditelný
		{
			flags[i]->flag_pole->draw(pbr_shader, cam);
			//flags[i]->flag_sphere->draw(pbr_shader, cam);	//OPOVAŽTE SE TO ZASE SMAZAT
			//flags[i]->hitbox->draw(metallic_shader, cam);
		}
	}

	/* portaly */
	pbr_shader->texture(pFrame_texture);
	pbr_shader->changeVec2({1, 1}, "uv_repeat");

	for(int i = 0;i < POCETPORTALU;i++)
	{
		portals[i]->portal_frame->draw(pbr_shader, cam);
	}

	/* objekty z objectloaderu - tux, shrek */
	pbr_shader->changeBool(false, "doParallaxMap");
	kamarádŽertoň->draw(pbr_shader, cam);
	shrek->draw(pbr_shader, cam);
	pbr_shader->changeBool(true, "doParallaxMap");

	/* boxiky */
	pbr_shader->texture(brick_texture);
	for (int i = 0; i < POCETBOXU; i++)
	{
		//scalování cihel, aby byly ve stejným poměru
		pbr_shader->changeVec2({box[i]->scale.x/6, box[i]->scale.y/8}, "uv_repeat");
		box[i]->draw(pbr_shader, cam);
	}

	/* vlajky - CLOTH*/
	pbr_shader->texture(flagCloth_texture);

	pbr_shader->changeVec2({1, 1}, "uv_repeat");
	pbr_shader->changeBool(true, "discardAlpha");
	//pbr_shader->changeBool(false, "doParallaxMap");

	for(int i = 0;i < POCETVLAJEK;i++)
	{
		if(player->superPower != NEVIDITELNOST || i != player->flagNum) //vlajka se nekreslí pokud je hráč neviditelný
			flags[i]->flag_cloth->draw(pbr_shader, cam);
		//flags[i]->hitbox->draw(metallic_shader, cam);
	}
	pbr_shader->changeBool(false, "discardAlpha");

	/* kovový věci - odlesk kovu (boxbox, tank, střely, okraj) */		//	BOX SHADER - TEXTURE + NORMAL SHADER
	metallic_shader->use();
	metallic_shader->changeVec3(lightposition,"light.position");
	metallic_shader->changeVec3(cam->position,"viewPos");

	/* boxbox */
	metallic_shader->texture(box_texture, "texture_map");
	metallic_shader->texture(boxMetal_texture, "metal_map");
	metallic_shader->changeVec2({1, 1}, "uv_resize");
	boxbox->draw(metallic_shader, cam);

	/* střely a portály */
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	mono_shader->use();
	if(player->shots.size())
		for(auto s = player->shots.begin();s != player->shots.end();s++)
		{
			mono_shader->changeVec3((*s)->color, "color");
			(*s)->projectile->draw(mono_shader, cam);
		}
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


	hud_shader->use();
	hud_shader->changeVec3({1.0, 1.0, 1.0}, "color"); /* barva většiny věci je bílá */

	/* kresli objekty - aréna, pyramidy, boxy, vlajky, portály, tanky, střely */
	for (int i = 0; i < 4; i++)
		borders[i]->draw(hud_shader, hud);

	for (int i = 0; i < POCETPYRAMID; i++)
		pyramid[i]->draw(hud_shader, hud);

	for (int i = 0; i < POCETBOXU; i++)
		box[i]->draw(hud_shader, hud);

	boxbox->draw(hud_shader, hud);

	for(int i = 0; i < POCETVLAJEK; i++)
	{
		flags[i]->flag_cloth->draw(hud_shader, hud);
		//flags[i]->flag_pole->draw(hud_shader, hud);
		//flags[i]->flag_sphere->draw(hud_shader, hud);
	}

	for(int i = 0;i < POCETPORTALU;i++)
	{
		if(portals[i]->revealed)
			hud_shader->changeVec3(portals[i]->color, "color");
		else
			hud_shader->changeVec3({1.0, 1.0, 1.0}, "color");
		portals[i]->portal_gate->draw(hud_shader, hud);
	}

	/* tank a střely kresli zeleně */
	hud_shader->changeVec3({0.0, 1.0, 0.0}, "color");

	player->draw(hud_shader, hud, true);

	for(auto s = player->shots.begin();s != player->shots.end();s++)
	{
		(*s)->projectile->draw(hud_shader, hud);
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
		player->bulletMovement(delta, POCETBOXU, POCETPYRAMID, POCETPORTALU, box, pyramid, borders, portals, boxbox, worldSize);
	}

	/*	cloth simulation vlajek	*/
	for(int i = 0;i < POCETVLAJEK;i++)
	{
		flags[i]->flag_cloth->update();
	}
}

void World::drawOnlyGround()
{
	pbr_shader->use();
	pbr_shader->changeBool(true, "doParallaxMap");
	pbr_shader->changeVec3(lightposition, "lightPositions");
	pbr_shader->changeVec3({255, 255, 255}, "lightColors");
	pbr_shader->changeVec2({50,50}, "uv_repeat"); //zmen uv souradnice zeme
	pbr_shader->changeVec3(cam->position, "viewPos");
	pbr_shader->texture(pebble_texture);

	ground->draw(pbr_shader, cam);
	pbr_shader->changeBool(false, "doParallaxMap");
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
	delete wall_texture;
	delete brick_texture;
	delete box_texture;
	delete boxMetal_texture;
	delete grass_texture;
	delete tank_texture_light;
	delete tank_texture_dark;
	delete pFrame_texture;
	delete metal_texture;
	delete flagCloth_texture;
	delete ground_texture;
	delete groundWet_texture;
	delete brick_texture;
	delete pebble_texture;

	delete žertoňovaTextura;
	delete shrekHead_texture;
	delete shrekBody_texture;

	delete cubemap_shader;
	delete png_shader;
	delete portal_gate_shader;
	delete pyramid_shader;
	delete metallic_shader;
	delete mono_shader;
	delete hud_shader;
	delete simplex_shader;

	delete player;
}
