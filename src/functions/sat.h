#ifndef SAT_H
#define SAT_H

#include "shape.h"

float collisionSize(OBB obj1, OBB obj2, glm::vec3 projectedAxis);
bool areColliding(OBB obj1, OBB obj2);

#endif // SAT_H
