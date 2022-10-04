#ifndef SPHERE_H
#define SPHERE_H
#include <GL/glew.h>
#include <glm/ext.hpp>
#include <shape.h>

class Sphere: public Shape
{
private:
	int vertexes;
	int indexes;
	GLfloat radius;
	GLfloat *vertex_array;
	GLint *index_array;

public:
	Sphere(float radius = 1);
	OBS getOBS();

private:
	void addTriangle(int &index, int n_th_node);
	void addVert(glm::vec3 pos, int &index, const float uv_x, const float uv_y);
	void write_triangles();
	void generate();
};

#endif // SPHERE_H
