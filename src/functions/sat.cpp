#include "sat.h"
#include <math.h>

float collisionSize(const glm::vec3& distance, const OBB &obj1, const OBB& obj2, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj = fabs(glm::dot(obj1.size.x * obj1.axisX, projectedAxis)) +
					fabs(glm::dot(obj1.size.y * obj1.axisY, projectedAxis)) +
					fabs(glm::dot(obj1.size.z * obj1.axisZ, projectedAxis)) +
					fabs(glm::dot(obj2.size.x * obj2.axisX, projectedAxis)) +
					fabs(glm::dot(obj2.size.y * obj2.axisY, projectedAxis)) +
					fabs(glm::dot(obj2.size.z * obj2.axisZ, projectedAxis));
	float projLenght = fabs(glm::dot(distance, projectedAxis));
	return objproj - projLenght;
}
bool areColliding(const OBB& obj1, const OBB& obj2)	//jestli existuje 3d kolize mezi objekty
{
	glm::vec3 distance = obj2.pos - obj1.pos;	//aby se nepocitalo nekolikrat
	if(collisionSize(distance, obj1, obj2, obj1.axisX) < 0 ||
		collisionSize(distance, obj1, obj2, obj1.axisY) < 0 ||
		collisionSize(distance, obj1, obj2, obj1.axisZ) < 0 ||
		collisionSize(distance, obj1, obj2, obj2.axisX) < 0 ||
		collisionSize(distance, obj1, obj2, obj2.axisY) < 0 ||
		collisionSize(distance, obj1, obj2, obj2.axisZ) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisX, obj2.axisX)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisX, obj2.axisY)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisX, obj2.axisZ)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisY, obj2.axisX)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisY, obj2.axisY)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisY, obj2.axisZ)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisZ, obj2.axisX)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisZ, obj2.axisY)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisZ, obj2.axisZ)) < 0)
		return false;

	return true;
}
glm::vec3 collisionAxis(const OBB& obj1, const OBB& obj2)	//musi byt nejdrive zkontrolovano, jestli existuje kolize, musi byt vsechny > 0
{
	float aMin = MAXFLOAT;
	float cs;	//ulozim collision size abych nemusela pocitat vyckrat
	glm::vec3 collidedAxis;
	glm::vec3 distance = obj2.pos - obj1.pos;
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisX)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, obj1.axisX) < 0 ? -obj1.axisX : obj1.axisX;
	}
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisY)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, obj1.axisY) < 0 ? -obj1.axisY : obj1.axisY;
	}
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisZ)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, obj1.axisZ) < 0 ? -obj1.axisZ : obj1.axisZ;
	}
	return collidedAxis * aMin;
}
