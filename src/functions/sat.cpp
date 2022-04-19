#include "sat.h"
#include <math.h>

float collisionSize(const OBB* obj1, const OBB* obj2, glm::vec3 projectedAxis)	//jak moc jsou v sobe na danou osu
{
	float objproj = fabs(glm::dot(obj1.size.x * obj1.axis[0], projectedAxis)) +
					fabs(glm::dot(obj1.size.y * obj1.axis[1], projectedAxis)) +
					fabs(glm::dot(obj2.size.x * obj2.axis[0], projectedAxis)) +
					fabs(glm::dot(obj2.size.y * obj2.axis[1], projectedAxis)) +
					fabs(glm::dot(obj2.size.z * obj2.axis[2], projectedAxis));
	float projLenght = glm::dot(obj1.pos - obj2.pos, projectedAxis);
	return objproj - projLenght;
}
bool areColliding(const OBB* obj1, const OBB* obj2)	//todo misto pole x y z
{
	for(int i = 0;i < 3;i++)
		if(collisionSize(obj1, obj2, obj1.axis[i]) < 0 || collisionSize(obj1, obj2, obj2.axis[i]) < 0)
			return false;
	for(int i = 0;i < 3;i++)
		for(int j = 0;j < 3;j++)
			if(collisionSize(obj1, obj2, glm::cross(obj1.axis[i], obj2.axis[j])) < 0)
				return false;
	return true;
}
