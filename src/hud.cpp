#include "hud.h"

Hud::Hud(): Camera(0, 0, 0)
{

}

void Hud::update()
{
	projection = glm::ortho(-400.f * width / height, 2000.f * width / height, -600.f, 1800.f, 0.1f, 200.0f);
	view = glm::lookAt(glm::vec3(0, 50, 0), glm::vec3(0, 0, 0), glm::vec3(0, 0, 1)); /* pevně daná minimapa */
}
