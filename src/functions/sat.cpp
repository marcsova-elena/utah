#include "sat.h"
#include <math.h>

float collisionSize(const OBB &obj1, const OBB& obj2, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj = fabs(glm::dot(obj1.size.x * obj1.axisX, projectedAxis)) +
					fabs(glm::dot(obj1.size.y * obj1.axisY, projectedAxis)) +
					fabs(glm::dot(obj2.size.x * obj2.axisX, projectedAxis)) +
					fabs(glm::dot(obj2.size.y * obj2.axisY, projectedAxis)) +
					fabs(glm::dot(obj2.size.z * obj2.axisZ, projectedAxis));
	float projLenght = glm::dot(obj1.pos - obj2.pos, projectedAxis);
	return objproj - projLenght;
}
bool areColliding(const OBB& obj1, const OBB& obj2)	//todo misto pole x y z
{
	//to do: predelat pole os na 3 samotny osy
	if(collisionSize(obj1, obj2, obj1.axisX) < 0 ||
		collisionSize(obj1, obj2, obj1.axisY) < 0 ||
		collisionSize(obj1, obj2, obj1.axisZ) < 0 ||
		collisionSize(obj1, obj2, obj2.axisX) < 0 ||
		collisionSize(obj1, obj2, obj2.axisY) < 0 ||
		collisionSize(obj1, obj2, obj2.axisZ) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisX, obj2.axisX)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisX, obj2.axisY)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisX, obj2.axisZ)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisY, obj2.axisX)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisY, obj2.axisY)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisY, obj2.axisZ)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisZ, obj2.axisX)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisZ, obj2.axisY)) < 0 ||
		collisionSize(obj1, obj2, glm::cross(obj1.axisZ, obj2.axisZ)) < 0)
		return false;

	return true;
}
