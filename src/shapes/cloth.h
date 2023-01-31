#ifndef CLOTH_H
#define CLOTH_H

#include <vector>
#include "shape.h"

class Cloth: public Shape
{
private:
		int segments = 20;
public:
		Cloth(int segments);
		void generate();
		void write();
		void update();
		OBB getOBB();

		GLfloat* va;
		GLint* ia;

		class Point
		{
		public:
			glm::vec3 current, previous;
			Point(float x, float y, float z);
			void move(glm::vec3 force);
			double inv_mass;
		};
		class Constraint
		{
		public:
			Point* p1, *p2;
			double squared_rest_length;
			Constraint(Point* p1, Point* p2);
			void satisfy();
		};

		std::vector<std::vector<Point*>> points;
		std::vector<Constraint*> constraints;
		int numPoints;
};

#endif // CLOTH_H
