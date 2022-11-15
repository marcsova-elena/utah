#include "sat.h"
#include <math.h>

/* hýbající objekt je druhej*/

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
	return  - projLenght + objproj;
}
bool areColliding(const OBB& obj1, const OBB& obj2)	//jestli existuje 3d kolize mezi objekty
{
	glm::vec3 distance = obj2.pos - obj1.pos;	//aby se nepocitalo nekolikrat
	const float k = 0;
	if(collisionSize(distance, obj1, obj2, obj1.axisX) < k ||
		collisionSize(distance, obj1, obj2, obj1.axisY) < k ||
		collisionSize(distance, obj1, obj2, obj1.axisZ) < k ||
		collisionSize(distance, obj1, obj2, obj2.axisX) < k ||
		collisionSize(distance, obj1, obj2, obj2.axisY) < k ||
		collisionSize(distance, obj1, obj2, obj2.axisZ) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisX, obj2.axisX)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisX, obj2.axisY)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisX, obj2.axisZ)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisY, obj2.axisX)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisY, obj2.axisY)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisY, obj2.axisZ)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisZ, obj2.axisX)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisZ, obj2.axisY)) < k ||
		collisionSize(distance, obj1, obj2, glm::cross(obj1.axisZ, obj2.axisZ)) < k )
		return false;

	return true;
}
glm::vec3 collisionAxis(const OBB& obj1, const OBB& obj2)	//musí být vybrána osa s nejmenší vzdáleností (nejprve musí být nějaká kolize -> areColliding)
{
	float aMin = MAXFLOAT;
	float cs;	//ulozim collision size abych nemusela pocitat vickrat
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

/*
 * PYRAMIDA X BOX
*/

float collisionSize(const glm::vec3& distance, const OBP &pyramid, const OBB& box, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj;

	glm::vec3 dist = box.pos - pyramid.pos;

	float x = glm::dot(pyramid.size.x * pyramid.axisX, projectedAxis);
	float y = glm::dot(pyramid.size.y * pyramid.axisY, projectedAxis);
	float z = glm::dot(pyramid.size.z * pyramid.axisZ, projectedAxis);

	if(glm::dot(dist, projectedAxis) > 0)
		objproj = fabs(fmax(-y -x -z, fmax(-y -x + z , fmax(-y + x - z, fmax(y, -y + x + z)))));
	else
		objproj = fabs(fmin(-y -x -z, fmin(-y -x + z , fmin(-y + x - z, fmin(y, -y + x + z)))));

	objproj +=	fabs(glm::dot(box.size.x * box.axisX, projectedAxis)) +
				fabs(glm::dot(box.size.y * box.axisY, projectedAxis)) +
				fabs(glm::dot(box.size.z * box.axisZ, projectedAxis));

	float projLenght = fabs(glm::dot(distance, projectedAxis));
	return objproj - projLenght;
}
bool areColliding(const OBP& pyramid, const OBB& box)	//jestli existuje 3d kolize mezi objekty
{

	const float k = 0.1;
	glm::vec3 distance = box.pos - pyramid.pos;	//aby se nepocitalo nekolikrat
	if(collisionSize(distance, pyramid, box, pyramid.axisN) < k ||
		collisionSize(distance, pyramid, box, pyramid.axisW) < k ||
		collisionSize(distance, pyramid, box, pyramid.axisS) < k ||
		collisionSize(distance, pyramid, box, pyramid.axisE) < k ||
		collisionSize(distance, pyramid, box, box.axisX) < k ||
		collisionSize(distance, pyramid, box, box.axisY) < k ||
		collisionSize(distance, pyramid, box, box.axisZ) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisN, box.axisX)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisN, box.axisY)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisN, box.axisZ)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisW, box.axisX)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisW, box.axisY)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisW, box.axisZ)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisS, box.axisX)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisS, box.axisY)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisS, box.axisZ)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisE, box.axisX)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisE, box.axisY)) < k ||
		collisionSize(distance, pyramid, box, glm::cross(pyramid.axisE, box.axisZ)) < k)
		return false;

	return true;
}
glm::vec3 collisionAxis(const OBP& pyramid, const OBB& box)	//musí být vybrána osa s nejmenší vzdáleností (nejprve musí být nějaká kolize -> areColliding)
{
	float aMin = MAXFLOAT;
	float cs;	//ulozim collision size abych nemusela pocitat vickrat
	glm::vec3 collidedAxis;
	glm::vec3 distance = box.pos - pyramid.pos;
	if((cs = collisionSize(distance, pyramid, box, pyramid.axisN)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = pyramid.axisZ;
	}
	if((cs = collisionSize(distance, pyramid, box, pyramid.axisW)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = -pyramid.axisX;
	}
	if((cs = collisionSize(distance, pyramid, box, pyramid.axisS)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = -pyramid.axisZ;
	}
	if((cs = collisionSize(distance, pyramid, box, pyramid.axisE)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = pyramid.axisX;
	}
	return collidedAxis * aMin;
}

/*
 * BOX X KOULE
 */

float collisionSize(const glm::vec3& distance, const OBB &box, const OBS &sphere, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj = fabs(glm::dot(box.size.x * box.axisX, projectedAxis)) +
					fabs(glm::dot(box.size.y * box.axisY, projectedAxis)) +
					fabs(glm::dot(box.size.z * box.axisZ, projectedAxis)) +
					fabs(sphere.radius);
	float projLenght = fabs(glm::dot(distance, projectedAxis));
	return objproj - projLenght;
}
bool areColliding(const OBB& box, const OBS& sphere)	//jestli existuje 3d kolize mezi objekty
{
	glm::vec3 distance = sphere.pos - box.pos;	//aby se nepocitalo nekolikrat
	if(collisionSize(distance, box, sphere, box.axisX) < 0 ||
		collisionSize(distance, box, sphere, box.axisY) < 0 ||
		collisionSize(distance, box, sphere, box.axisZ) < 0 ||
		collisionSize(distance, box, sphere, distance) < 0 ||
		collisionSize(distance, box, sphere, glm::cross(distance, box.axisX)) < 0 ||
		collisionSize(distance, box, sphere, glm::cross(distance, box.axisY)) < 0 ||
		collisionSize(distance, box, sphere, glm::cross(distance, box.axisZ)) < 0)
		return false;

	return true;
}
glm::vec3 collisionAxis(const OBB& box, const OBS& sphere)	//musí být vybrána osa s nejmenší vzdáleností (nejprve musí být nějaká kolize -> areColliding)
{
	float aMin = MAXFLOAT;
	float cs;	//ulozim collision size abych nemusela pocitat vickrat
	glm::vec3 collidedAxis;
	glm::vec3 distance = sphere.pos - box.pos;
	if((cs = collisionSize(distance, box, sphere, box.axisX)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, box.axisX) < 0 ? -box.axisX : box.axisX;
	}
	if((cs = collisionSize(distance, box, sphere, box.axisY)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, box.axisY) < 0 ? -box.axisY : box.axisY;
	}
	if((cs = collisionSize(distance, box, sphere, box.axisZ)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = glm::dot(distance, box.axisZ) < 0 ? -box.axisZ : box.axisZ;
	}
	return collidedAxis * aMin;
}


/*
 * PYRAMIDA X KOULE
 */


float collisionSize(const glm::vec3& distance, const OBP &pyramid, const OBS& sphere, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj;

	glm::vec3 dist = sphere.pos - pyramid.pos;

	float x = glm::dot(pyramid.size.x * pyramid.axisX, projectedAxis);
	float y = glm::dot(pyramid.size.y * pyramid.axisY, projectedAxis);
	float z = glm::dot(pyramid.size.z * pyramid.axisZ, projectedAxis);

	if(glm::dot(dist, projectedAxis) > 0)
		objproj = fabs(fmax(-y -x -z, fmax(-y -x + z , fmax(-y + x - z, fmax(y, -y + x + z)))));
	else
		objproj = fabs(fmin(-y -x -z, fmin(-y -x + z , fmin(-y + x - z, fmin(y, -y + x + z)))));

	objproj += fabs(sphere.radius);

	float projLenght = fabs(glm::dot(distance, projectedAxis));
	return objproj - projLenght;
}
bool areColliding(const OBP& pyramid, const OBS& sphere)	//jestli existuje 3d kolize mezi objekty
{
	glm::vec3 distance = sphere.pos - pyramid.pos;	//aby se nepocitalo nekolikrat
	if(collisionSize(distance, pyramid, sphere, pyramid.axisN) < 0 ||
		collisionSize(distance, pyramid, sphere, pyramid.axisS) < 0 ||
		collisionSize(distance, pyramid, sphere, pyramid.axisW) < 0 ||
		collisionSize(distance, pyramid, sphere, pyramid.axisE) < 0 ||
		collisionSize(distance, pyramid, sphere, distance) < 0 ||
		collisionSize(distance, pyramid, sphere, glm::cross(distance, pyramid.axisN)) < 0 ||
		collisionSize(distance, pyramid, sphere, glm::cross(distance, pyramid.axisS)) < 0 ||
		collisionSize(distance, pyramid, sphere, glm::cross(distance, pyramid.axisW)) < 0 ||
		collisionSize(distance, pyramid, sphere, glm::cross(distance, pyramid.axisE)) < 0)
		return false;

	return true;
}
glm::vec3 collisionAxis(const OBP& pyramid, const OBS& sphere)	//musí být vybrána osa s nejmenší vzdáleností (nejprve musí být nějaká kolize -> areColliding)
{
	float aMin = MAXFLOAT;
	float cs;	//ulozim collision size abych nemusela pocitat vickrat
	glm::vec3 collidedAxis;
	glm::vec3 distance = sphere.pos - pyramid.pos;
	if((cs = collisionSize(distance, pyramid, sphere, pyramid.axisN)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = pyramid.axisZ;
	}
	if((cs = collisionSize(distance, pyramid, sphere, pyramid.axisW)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = -pyramid.axisX;
	}
	if((cs = collisionSize(distance, pyramid, sphere, pyramid.axisS)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = -pyramid.axisZ;
	}
	if((cs = collisionSize(distance, pyramid, sphere, pyramid.axisE)) > 0 && cs < aMin)
	{
		aMin = cs;
		collidedAxis = pyramid.axisX;
	}
	return collidedAxis * aMin;
}
