#ifndef SAT_H
#define SAT_H

#include "shape.h"

//	BOX X BOX
float collisionSize(const glm::vec3 &distance, const OBB &obj1, const OBB &obj2, glm::vec3 projectedAxis);
bool areColliding(const OBB &obj1, const OBB &obj2);
glm::vec3 collisionAxis(const OBB &obj1, const OBB &obj2);

//PYRAMIDA X BOX
float collisionSize(const glm::vec3 &distance, const OBP &pyramid, const OBB &box, glm::vec3 projectedAxis);
bool areColliding(const OBP &pyramid, const OBB &box);
glm::vec3 collisionAxis(const OBP &pyramid, const OBB &box);

//BOX X KOULE
float collisionSize(const glm::vec3 &distance, const OBB& box, const OBS& sphere, glm::vec3 projectedAxis);
bool areColliding(const OBB &box, const OBS &sphere);
glm::vec3 collisionAxis(const OBB &box, const OBS &sphere);

//PYRAMIDA X KOULE
float collisionSize(const glm::vec3 &distance, const OBP& pyramid, const OBS& sphere, glm::vec3 projectedAxis);
bool areColliding(const OBP &pyramid, const OBS &sphere);
glm::vec3 collisionAxis(const OBP &pyramid, const OBS &sphere);

#endif // SAT_H
