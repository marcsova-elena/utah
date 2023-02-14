#include "cloth.h"

#define POS(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define COL(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define UV(x, y) va[n++] = x; va[n++] = y;
#define NORM(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define TAN(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;
#define BITAN(x, y, z) va[n++] = x; va[n++] = y; va[n++] = z;

Cloth::Cloth(int segments) : Shape()
{
	deleteVao();	//smaze vao, jinak se delaji furt nove frame buffery a program papa ramku

	this->segments = segments;
	numPoints = segments + 1;
	va = new GLfloat[numPoints * numPoints * 17];
	ia = new GLint[segments * segments * 6];

	points.resize(numPoints);
	for(int i = 0;i < numPoints;i++)
		points[i].resize(numPoints);
	generate();
	write();

	int atributes[] = {3, 3, 2, 3, 3, 3};
	init(va, ia, sizeof(va), sizeof(ia), atributes, sizeof(atributes));

	/*body s nekonecnou hmotnosti - jsou pridelane k vlajce*/
	points[0][0]->inv_mass = 0;
	points[0][int(numPoints/2)]->inv_mass = 0;
	points[0][numPoints - 1]->inv_mass = 0;
}

void Cloth::generate()
{
	int n = 0;
	int num_points = segments + 1;
	for(int j = 0;j < segments;j++)
		for(int i = 0;i < segments;i++)
		{
			ia[n++] = i + num_points * j;
			ia[n++] = i + 1 + num_points * j;
			ia[n++] = i + num_points * (j+1);

			ia[n++] = i + 1 + num_points * j;
			ia[n++] = i + num_points * (j+1);
			ia[n++] = i + 1 + num_points * (j+1);
		}

	float shift = 2.0 / segments;
	float xx = -1;
	for(int x = 0; x < numPoints; x++)
	{
		float yy = -1;
		for(int y = 0; y < numPoints; y++)
		{
			points[x][y] = new Point(xx, yy, 0);	//sin(xx*3.14)
			yy += shift;
		}
		xx += shift;
	}
	for(int x = 0;x < numPoints;x++)
		for(int y = 0;y < numPoints;y++)
		{
			if(x != numPoints - 1)
				constraints.push_back(new Constraint(points[x][y], points[x + 1][y]));
			if(y != numPoints - 1)
				constraints.push_back(new Constraint(points[x][y], points[x][y + 1]));
		}
}

void Cloth::write()
{
	int n = 0;
	//va
	for(int x = 0; x < numPoints; x++)
	{
		for(int y = 0; y < numPoints; y++)
		{
			POS(points[x][y]->current.x,points[x][y]->current.y,points[x][y]->current.z);
			COL(r, g, b);
			UV(x, y);
			NORM(0, 1, 0);
			TAN(0, 0, 1);
			BITAN(1, 0, 0);
		}
	}
}

/*	update veci	*/
Cloth::Point::Point(float x, float y, float z)
{
	current = previous - glm::vec3(x, y, z);
	inv_mass = 1;
}
void Cloth::Point::move(glm::vec3 force)
{
	/*	Kromě upevněných bodů	*/
	if(inv_mass != 0)
	{
		glm::vec3 new_pos = (current * 1.99) - (previous * 0.99) + force;
		previous = current;
		current = new_pos;
	}
}
Cloth::Constraint::Constraint(Point *p1, Point *p2) : p1(p1), p2(p2)
{
	double rest_length = glm::length(p1->current - p2->current);
	squared_rest_length = rest_length * rest_length;
}
void Cloth::Constraint::satisfy()
{
	glm::vec3 delta = p2->current - p1->current;

	double d = glm::dot(delta, delta);
	double diff = (d - squared_rest_length) / ((squared_rest_length + d) * (p1->inv_mass + p2->inv_mass));

	if(p1->inv_mass != 0) p1->current += p1->inv_mass * diff * delta;
	if(p2->inv_mass != 0) p2->current -= p2->inv_mass * diff * delta;
}
float rnd(float max)
{
	return (float)rand() / RAND_MAX * max;
}

void Cloth::update()
{
	for(int i = 0; i < numPoints; i++)
		for(int j = 0; j < numPoints; j++)
		{
			points[i][j]->move(glm::vec3(0.0 - rnd(1.0), -0.5 + rnd(0.2) - 0.1, rnd(10) - 5) * 0.0025);
		}

	for(int j = 0; j < 2; j++)
	{
		for(auto i: constraints)
			i->satisfy();
	}

	write();
	int atributes[] = {3, 3, 2, 3, 3, 3};
	init(va, ia, sizeof(GLfloat) * numPoints * numPoints * 17,
	sizeof(GLint) * segments * segments * 6, atributes, sizeof(atributes));
}
