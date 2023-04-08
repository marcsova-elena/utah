#include "hud.h"

Hud::Hud(): Camera(0, 0, 0)
{

}

void Hud::update()
{
	if(!maximize) //normální velikost mapy (v levem dolnim rohu)
		projection = glm::ortho(-350.f * width / height, 2000.f * width / height, -600.f, 1800.f, 0.1f, 200.0f);
	else //zvětšená mapa
		projection = glm::ortho(-500.f * width / height, 500.f * width / height, -521.f, 520.f, 0.1f, 200.0f);

	view = glm::lookAt(glm::vec3(0, 50, 0), glm::vec3(0, 0, 0), glm::vec3(0, 0, 1)); /* pevně daná minimapa */
}

/*fullscreen projection matrix*/
//projection = glm::ortho(-272.f * width / height, 272.f * width / height, -501.f, 500.f, 0.1f, 200.0f);
