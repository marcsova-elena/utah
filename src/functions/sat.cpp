#include "sat.h"
#include <math.h>

float collisionSize(const OBB &obj1, const OBB& obj2, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj = fabs(glm::dot(obj1.size.x * obj1.axis[0], projectedAxis)) +
					fabs(glm::dot(obj1.size.y * obj1.axis[1], projectedAxis)) +
					fabs(glm::dot(obj2.size.x * obj2.axis[0], projectedAxis)) +
					fabs(glm::dot(obj2.size.y * obj2.axis[1], projectedAxis)) +
					fabs(glm::dot(obj2.size.z * obj2.axis[2], projectedAxis));
	float projLenght = glm::dot(obj1.pos - obj2.pos, projectedAxis);
	return objproj - projLenght;
}
bool areColliding(const OBB& obj1, const OBB& obj2)	//todo misto pole x y z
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
