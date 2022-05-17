#include "sat.h"
#include <math.h>

/*
	BOX X BOX
*/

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
		printf("x %f\n", cs);
	}
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisY)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, obj1.axisY) < 0 ? -obj1.axisY : obj1.axisY;
		printf("y %f\n",cs );
	}
	printf("z - %f \n", collisionSize(distance, obj1, obj2, obj1.axisZ));
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisZ)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, obj1.axisZ) < 0 ? -obj1.axisZ : obj1.axisZ;
		printf("z %f\n",cs);
	}
	return collidedAxis * aMin;
}

/*
 * PYRAMIDA X BOX
*/

float collisionSize(const glm::vec3& distance, const OBP &obj1, const OBB& obj2, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj;

	glm::vec3 dist = obj2.pos - obj1.pos;

	float x = glm::dot(obj1.size.x * obj1.axisX, projectedAxis);
	float y = glm::dot(obj1.size.y * obj1.axisY, projectedAxis);
	float z = glm::dot(obj1.size.z * obj1.axisZ, projectedAxis);

	if(glm::dot(dist, projectedAxis) > 0)
		objproj = fabs(fmax(-y -x -z, fmax(-y -x + z , fmax(-y + x - z, fmax(y, -y + x + z)))));
	else
		objproj = fabs(fmin(-y -x -z, fmin(-y -x + z , fmin(-y + x - z, fmin(y, -y + x + z)))));

	objproj +=	fabs(glm::dot(obj2.size.x * obj2.axisX, projectedAxis)) +
				fabs(glm::dot(obj2.size.y * obj2.axisY, projectedAxis)) +
				fabs(glm::dot(obj2.size.z * obj2.axisZ, projectedAxis));

	float projLenght = fabs(glm::dot(distance, projectedAxis));
	return objproj - projLenght;
}
bool areColliding(const OBP& obj1, const OBB& obj2)	//jestli existuje 3d kolize mezi objekty
{
	glm::vec3 distance = obj2.pos - obj1.pos;	//aby se nepocitalo nekolikrat
	if(collisionSize(distance, obj1, obj2, obj1.axisN) < 0 ||
		collisionSize(distance, obj1, obj2, obj1.axisW) < 0 ||
		collisionSize(distance, obj1, obj2, obj1.axisS) < 0 ||
		collisionSize(distance, obj1, obj2, obj1.axisE) < 0 ||
		collisionSize(distance, obj1, obj2, obj2.axisX) < 0 ||
		collisionSize(distance, obj1, obj2, obj2.axisY) < 0 ||
		collisionSize(distance, obj1, obj2, obj2.axisZ) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisN, obj2.axisX)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisN, obj2.axisY)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisN, obj2.axisZ)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisW, obj2.axisX)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisW, obj2.axisY)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisW, obj2.axisZ)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisS, obj2.axisX)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisS, obj2.axisY)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisS, obj2.axisZ)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisE, obj2.axisX)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisE, obj2.axisY)) < 0 ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisE, obj2.axisZ)) < 0)
		return false;

	return true;
}
glm::vec3 collisionAxis(const OBP& obj1, const OBB& obj2)	//musi byt nejdrive zkontrolovano, jestli existuje kolize, musi byt vsechny > 0
{
	float aMin = MAXFLOAT;
	float cs;	//ulozim collision size abych nemusela pocitat vyckrat
	glm::vec3 collidedAxis;
	glm::vec3 distance = obj2.pos - obj1.pos;
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisN)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = obj1.axisZ;
	}
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisW)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = -obj1.axisX;
	}
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisS)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = -obj1.axisZ;
	}
	if((cs = collisionSize(distance, obj1, obj2, obj1.axisE)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = obj1.axisX;
	}
	return collidedAxis * aMin;
}
