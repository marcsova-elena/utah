#include "world.h"
#include "enet.h"

World::World(int size_x, int size_y, bool connected) //vytvoř objekty
{
	worldSize.x = size_x;
	worldSize.y = size_y;

    /* Shadery */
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

    /* TexturePack - pro přidaní nového stačí předpona k texturám */
    wall_texture = new TexturePack("data/Concrete_Wall_008_SD/Concrete_Wall_008_");
    pFrame_texture = new TexturePack("data/Metal_Hammered_002_SD/Metal_Hammered_002_4K_");
    metal_texture = new TexturePack("data/Metal_006_SD/Metal_006_");
    flagCloth_texture = new TexturePack("data/Fabric_polyester_003_SD/Fabric_polyester_003_", true, false);
    ground_texture = new TexturePack("data/Ground_Dirt_007_SD/Ground_Dirt_007_", false, false);
    groundWet_texture = new TexturePack("data/Ground_Wet_002_SD/Ground_Wet_002_");
    brick_texture = new TexturePack("data/harshbricks-bl/harshbricks-", false, true, false);
    pebble_texture = new TexturePack("data/Pebbles/Pebbles_026_", false, false);

    /* textury objloader objektů (3d modelů) */
    žertoňovaTextura = new TexturePack("data/blender/Tux/tuxpenguin_v2_Material.001_", false, true, false);
    shrekHead_texture = new TexturePack("data/blender/shrek/textures/ShrekHead_", false, false, false);
    shrekBody_texture = new TexturePack("data/blender/shrek/textures/ShrekBody_", false, false, false);

	kamarádŽertoň = new ObjLoader("data/blender/Tux/tuxpenguin_v2.obj");
	kamarádŽertoň->setPosition(worldSize.x > 50 ? 30 : 10, 20, 0); //kresli tucnaka na boxbox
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
//	for(int i = 0;i < 1;i++)
//		enemies.push_back(new Enemy(0, POCETVLAJEK));

	//skybox
	skybox = new Box();

	lake = new Quad();
	lake->setPosition(0, 0, 0)
		->rotate(90, false, true, false)
		->setScale(worldSize.x, worldSize.y, 1);

	ground = new Quad();
	ground->setPosition(0, 0, 0)
		  ->rotate(-90, false, true, false)
		  ->setScale(worldSize.x, worldSize.y, 1);

	//tráva
	grass = new Quad();

    /* arena */
    for (int i = 0; i < 4; i++)
    {
        borders[i] = new Quad();
        borders[i]->setScale(worldSize.x, 10, worldSize.y);
        if (i < 2)
        {
            borders[i]->rotate(90, false, false, true)
                ->setScale(worldSize.y, 10, worldSize.y)	//preskaluje kdyz je y-ova velikost sveta vetsi
                ->setPosition(worldSize.x * pow(-1, i), 10, 0);	//presune nahoru a dolu dle current iterace
        }
        else
            borders[i]->setPosition(0, 10, worldSize.y * pow(-1, i));
    }

    //boxbox
    boxbox = new Box();
    boxbox->setScale(10); //10
    boxbox->setPosition(worldSize.x > 50 ? 30 : 10, boxbox->scale.y, 0); //at' se to nespawnuje někde v háji

    // if(!connected)
    // {
    // 	if(noSpawnBuildings)	//if true, makes a rectangle around spawn without any buildings
    // 	{
    // 		if(independentNoSpawn)	//is independent on world size
    // 		{
    // 			emptyDistance.x = noSpawn.x;
    // 			emptyDistance.y = noSpawn.y;
    // 		}
    // 		else
    // 		{
    // 			emptyDistance.x = int(worldSize.x / 10); //prostor ve středu světa, kde se negenerujou objekty (boxy, pyramidy, portály)
    // 			emptyDistance.y = int(worldSize.y / 10);
    // 		}
    // 	}

    // 	/* vytvoř budovy (boxy) */
    // 	for (int i = 0; i < POCETBOXU; i++)
    // 	{
    // 		int height = rand() % 3 * 5 + 8;	//min byl 10
    // 		int radius = (rand() % 10) + 10; //velikost objektu (pouze souřadnice x a z)
    // 		int worldSizeRadX = worldSize.x - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
    // 		int worldSizeRadY = worldSize.y - sqrt(2) * radius;
    // 		int positionX = (rand() % int(worldSizeRadX - emptyDistance.x) + emptyDistance.x) * pow(-1, rand() % 2);	//dela svedskou vlajku
    // 		int positionZ = (rand() % int(worldSizeRadY - emptyDistance.y) + emptyDistance.y) * pow(-1, rand() % 2);

    // 		box.push_back(new Box());
    // 		box.back()->setScale(radius, height, radius)->setPosition(positionX, height, positionZ);

    // 		//nahodne otoceni nekterych kostek
    // 		int rotateChance = rand() % 10;
    // 		if(rotateChance > 2)
    // 		{
    // 			int angle = rand() % 360;
    // 			box[i]->rotate(float(angle), false, false, true);
    // 		}
    // 	}

    // 	/* vytvoř pyramidy */
    // 	for (int i = 0; i < POCETPYRAMID; i++)
    // 	{
    // 		int radius = (rand() % 10) + 10; //velikost objektu
    // 		int worldSizeRadX = worldSize.x - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
    // 		int worldSizeRadY = worldSize.y - sqrt(2) * radius;
    // 		int positionX = (rand() % int(worldSizeRadX - emptyDistance.x) + emptyDistance.x) * pow(-1, rand() % 2);
    // 		int positionZ = (rand() % int(worldSizeRadY - emptyDistance.y) + emptyDistance.y) * pow(-1, rand() % 2);

    // 		pyramid.push_back(new Pyramid());
    // 		pyramid.back()->setScale(radius)->setPosition(positionX, radius, positionZ);

    // 		//nahodne otoceni nekterych kostek
    // 		int rotateChance = rand() % 10;
    // 		if(rotateChance > 2)
    // 		{
    // 			int angle = rand() % 360;
    // 			pyramid[i]->rotate(float(angle), false, false, true);
    // 		}
    // 	}
    // 	/* vytvor vlajky */
    // 	for(int i = 0;i < POCETVLAJEK; i++)
    // 	{
    // 		int worldSizeRadX = worldSize.x - sqrt(2); //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
    // 		int worldSizeRadY = worldSize.y - sqrt(2);
    // 		int positionX = (rand() % int(worldSizeRadX - emptyDistance.x) + emptyDistance.x) * pow(-1, rand() % 2);
    // 		int positionZ = (rand() % int(worldSizeRadY - emptyDistance.y) + emptyDistance.y) * pow(-1, rand() % 2);

    // 		flags[i] = new Flag(player);
    // 		flags[i]->setPosition(positionX, 0, positionZ);

    // 		//nahodne otoceni nekterych kostek
    // 		int rotateChance = rand() % 10;
    // 		if(rotateChance > 2)
    // 		{
    // 			int angle = rand() % 180;
    // 			portals[i]->rotate(float(angle), false, false, true);
    // 		}
    // 	}

    // 	/* vytvor portaly */
    // 	for (int i = 0; i < POCETPORTALU; i++)
    // 	{
    // 		int radius = 8; //velikost objektu	//8
    // 		int worldSizeRadX = worldSize.x - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
    // 		int worldSizeRadY = worldSize.y - sqrt(2) * radius;
    // 		int positionX = (rand() % int(worldSizeRadX - emptyDistance.x) + emptyDistance.x) * pow(-1, rand() % 2);
    // 		int positionZ = (rand() % int(worldSizeRadY - emptyDistance.y) + emptyDistance.y) * pow(-1, rand() % 2);

    // 		portals[i] = new Teleport(radius, i);
    // 		portals[i]->setPosition(positionX, 0, positionZ);

    // 		//nahodne otoceni nekterych kostek
    // 		int rotateChance = rand() % 10;
    // 		if(rotateChance > 2)
    // 		{
    // 			int angle = rand() % 180;
    // 			portals[i]->rotate(float(angle), false, false, true);
    // 		}
    // 	}

    // 	/* parovani portalu */
    // 	for(int i = 0; i < POCETPORTALU; i += 2)
    // 	{
    // 		portals[i]->connectedPortal = portals[i + 1];
    // 		portals[i+1]->connectedPortal = portals[i];
    // 	}
    // }
}

void World::draw(double dt, bool drawGround)
{
	/* světlo */
	const int lightradius = 20;	//20
	if(staticLightSource)
		lightposition = glm::vec3(-worldSize.x, worldSize.x/2, -worldSize.y);	//worldSize/2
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
	png_shader->changeVec2(glm::vec2(worldSize.x - 4, worldSize.y - 4), "worldSize");	//zmenit na worldsize.x a worldsize.y
	grass->drawInstanced(png_shader, cam, POCETTRSU);

	/* pyramidy */	//PROCEDURALNI PYRAMIDY
	pyramid_shader->use();		//	MARBLE SHADER
	pyramid_shader->changeVec3(lightposition, "light.position");
	pyramid_shader->changeVec3(cam->position, "viewPos");

    for (auto i : pyramid)
        i->draw(pyramid_shader, cam);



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
	for(auto i : enemies)
		if(i->shots.size())
			for(auto s = i->shots.begin();s != i->shots.end();s++)
			{
				count++;
				(*s)->lightShader(pbr_shader, count);
			}
	pbr_shader->changeInt(count+1, "numOfLights");	//todo: checknout jestli je treba +1

	pbr_shader->changeVec3(cam->position, "viewPos");
	pbr_shader->texture(wall_texture);	//stena

	pbr_shader->changeVec2({50, 1}, "uv_repeat"); //zmen uv souradnice okraju
	for (int i = 0; i < 4; i++)
	{
        borders[i]->draw(pbr_shader, cam);
		pbr_shader->changeMat4(borders[i]->getMatrix(), "model");
	}

    /* tank */
    pbr_shader->texture(metal_texture);
	pbr_shader->changeVec2({1, 1}, "uv_repeat");
    if(player->id != -1)
        player->draw(pbr_shader, cam);
	for(auto i : enemies)
		i->draw(pbr_shader, cam);

	/* vlajky - flag pole a kulicka nahore */
	pbr_shader->texture(metal_texture);
	for(int i = 0;i < POCETVLAJEK;i++)
	{
        if(player->superPower != NEVIDITELNOST || i != player->flagNum)	//vlajka se nekreslí pokud je hráč neviditelný
		{
			flags[i]->flag_pole->draw(pbr_shader, cam);
            //flags[i]->flag_sphere->draw(pbr_shader, cam);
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
    for(auto i : box)
	{
		//scalování cihel, aby byly ve stejným poměru
        pbr_shader->changeVec2({i->scale.x/6, i->scale.y/8}, "uv_repeat");
        i->draw(pbr_shader, cam);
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
	for(auto i : enemies)
		if(i->shots.size())
			for(auto s = i->shots.begin();s != i->shots.end();s++)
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

    for (auto i : pyramid)
        i->draw(hud_shader, hud);

    for (auto i : box)
        i->draw(hud_shader, hud);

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

	/* nepřátelé červeně */
	hud_shader->changeVec3({1.0, 0.2, 0.2}, "color");

	for(auto i : enemies)
		i->draw(hud_shader, hud);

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
		/* Player */
		player->update(delta, cam, POCETBOXU, POCETPYRAMID, POCETPORTALU, POCETVLAJEK, box, pyramid, flags, borders, portals, boxbox);
		player->bulletMovement(delta, POCETBOXU, POCETPYRAMID, POCETPORTALU, box, pyramid, borders, portals, boxbox, enemies);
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
void World::parseWorldInfo(char *wrldInfoLine)
{
	printf("Parsing information about world\n");
	int nBox = 0;
	int nPyramid = 0;

	glm::vec3 pos;
	glm::vec3 scale;
	float yaw;

    while((wrldInfoLine = strtok(NULL, "\n")))
	{
		if(sscanf(wrldInfoLine, "box %d", &nBox) == 1)
			continue;
		if(sscanf(wrldInfoLine, "pyramid %d", &nPyramid) == 1)
			continue;
        if(nBox && sscanf(wrldInfoLine, "%f, %f, %f, %f, %f, %f, %f", &pos.x, &pos.y, &pos.z, &scale.x, &scale.y, &scale.z, &yaw) == 7)
		{
            box.push_back(new Box());
            box.back()->setScale(scale)->setPosition(pos)->rotate(0, 0, yaw);
			nBox--;
		}
        else if(nPyramid && sscanf(wrldInfoLine, "%f, %f, %f, %f, %f, %f, %f", &pos.x, &pos.y, &pos.z, &scale.x, &scale.y, &scale.z, &yaw) == 7)
		{
            pyramid.push_back(new Pyramid());
            pyramid.back()->setScale(scale)->setPosition(pos)->rotate(0, 0, yaw);
			nPyramid--;
		}
	}
}
std::string World::generateWorld()
{
    if(noSpawnBuildings)	//if true, makes a rectangle around spawn without any buildings
    {
        if(independentNoSpawn)	//is independent on world size
        {
            emptyDistance.x = noSpawn.x;
            emptyDistance.y = noSpawn.y;
        }
        else
        {
            emptyDistance.x = int(worldSize.x / 10); //prostor ve středu světa, kde se negenerujou objekty (boxy, pyramidy, portály)
            emptyDistance.y = int(worldSize.y / 10);
        }
    }

    /* vytvoř budovy (boxy) */
    for (int i = 0; i < POCETBOXU; i++)
    {
        int height = rand() % 3 * 5 + 8;	//min byl 10
        int radius = (rand() % 10) + 10; //velikost objektu (pouze souřadnice x a z)
        int worldSizeRadX = worldSize.x - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
        int worldSizeRadY = worldSize.y - sqrt(2) * radius;
        int positionX = (rand() % int(worldSizeRadX - emptyDistance.x) + emptyDistance.x) * pow(-1, rand() % 2);	//dela svedskou vlajku
        int positionZ = (rand() % int(worldSizeRadY - emptyDistance.y) + emptyDistance.y) * pow(-1, rand() % 2);

        box.push_back(new Box());
        box.back()->setScale(radius, height, radius)->setPosition(positionX, height, positionZ);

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
        int worldSizeRadX = worldSize.x - sqrt(2) * radius; //velikost světa zmenšená, aby objekty nebyly částečně mimo arénu
        int worldSizeRadY = worldSize.y - sqrt(2) * radius;
        int positionX = (rand() % int(worldSizeRadX - emptyDistance.x) + emptyDistance.x) * pow(-1, rand() % 2);
        int positionZ = (rand() % int(worldSizeRadY - emptyDistance.y) + emptyDistance.y) * pow(-1, rand() % 2);

        pyramid.push_back(new Pyramid());
        pyramid.back()->setScale(radius)->setPosition(positionX, radius, positionZ);

        //nahodne otoceni nekterych kostek
        int rotateChance = rand() % 10;
        if(rotateChance > 2)
        {
            int angle = rand() % 360;
            pyramid[i]->rotate(float(angle), false, false, true);
        }
    }
    char worldInfo[500];
    sprintf(worldInfo, "box %d", box.size());
    std::string m = worldInfo;
	for(auto i : box)
	{
        char info[150];
        sprintf(info, "%f, %f, %f, %f, %f, %f, %f\n", &i->position.x, &i->position.y, &i->position.z, &i->scale.x, &i->scale.y, &i->scale.z, &i->yaw);
        m += info;
    }
    sprintf(worldInfo, "pyramid %d", pyramid.size());
    for(auto i : pyramid)
    {
        char info[150];
        sprintf(info, "%f, %f, %f, %f, %f, %f, %f\n", &i->position.x, &i->position.y, &i->position.z, &i->scale.x, &i->scale.y, &i->scale.z, &i->yaw);
        m += info;
    }
    return m;
}
World::~World()
{
    for(auto i : box)	delete i;
    for(auto i : pyramid)	delete i;
	for(auto i : borders)	delete i;
	for(auto i : portals)	delete i;
	for(auto i : flags)	delete i;
	for(auto i : enemies) delete i;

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
