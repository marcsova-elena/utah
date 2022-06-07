#ifndef SAT_H
#define SAT_H

#include "shape.h"

float collisionSize(const glm::vec3 &distance, const OBB &obj1, const OBB &obj2, glm::vec3 projectedAxis);
bool areColliding(const OBB &obj1, const OBB &obj2);
glm::vec3 collisionAxis(const OBB &obj1, const OBB &obj2);

float collisionSize(const glm::vec3 &distance, const OBP &obj1, const OBB &obj2, glm::vec3 projectedAxis);
bool areColliding(const OBP &obj1, const OBB &obj2);
glm::vec3 collisionAxis(const OBP &obj1, const OBB &obj2);

#endif // SAT_H
