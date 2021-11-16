#include "camera.h"

Camera::Camera()
{
    x = 0, y = 1.25, z = 2;
}
void Camera::move()
{
    /* View matice otočí a namíří svět do pohledu kamery. */
    view = glm::lookAt
    (
            glm::vec3(x, y, z),     // position
            glm::vec3(0, 1, 0),     // look at
            glm::vec3(0, 1, 0)      // up
    );
}
