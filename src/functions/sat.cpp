#include "sat.h"
#include <math.h>

float collisionSize(OBB obj1, OBB obj2, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj1 = fabs(glm::dot(obj1.size.x * obj1.axis[0], projectedAxis)) +
					 fabs(glm::dot(obj1.size.y * obj1.axis[1], projectedAxis)) +
					 fabs(glm::dot(obj1.size.z * obj1.axis[2], projectedAxis));
	float objproj2 = fabs(glm::dot(obj2.size.x * obj2.axis[0], projectedAxis)) +
					 fabs(glm::dot(obj2.size.y * obj2.axis[1], projectedAxis)) +
					 fabs(glm::dot(obj2.size.z * obj2.axis[2], projectedAxis));
	float projLenght = glm::dot(obj1.pos - obj2.pos, projectedAxis);
	return (objproj1 + objproj2) - projLenght;
}
bool areColliding(OBB obj1, OBB obj2)
{
	//to do: predelat pole os na 3 samotny osy
	if(collisionSize(obj1, obj2, obj1.axis[0]) < 0 ||
		collisionSize(obj1, obj2, obj1.axis[1]) < 0 ||
		collisionSize(obj1, obj2, obj1.axis[2]) < 0 ||
		collisionSize(obj1, obj2, obj2.axis[0]) < 0 ||
		collisionSize(obj1, obj2, obj2.axis[1]) < 0 ||
		collisionSize(obj1, obj2, obj2.axis[2]) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[0], obj2.axis[0])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[0], obj2.axis[1])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[0], obj2.axis[2])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[1], obj2.axis[0])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[1], obj2.axis[1])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[1], obj2.axis[2])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[2], obj2.axis[0])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[2], obj2.axis[1])) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axis[2], obj2.axis[2])) < 0)
		return false;

	return true;
}
