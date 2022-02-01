#ifndef SPHERE_H
#define SPHERE_H
#include <GL/glew.h>
#include <glm/ext.hpp>

class Sphere
{
private:
    GLfloat radius;
    GLfloat *vertex_array;
    GLfloat *index_array;
public:
    Sphere(float radius);
    GLfloat * generate();
    void addVert(glm::vec3 pos, int &index, const float uv_x, const float uv_y);
    void addTriangle(int &index, int max_size, int n_th_node);
};

#endif // SPHERE_H
