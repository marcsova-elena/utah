#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "utils.h"

using namespace std;

class Camera
{
public:
    Camera();
    GLfloat x, y, z;
    void move();
    glm::mat4 view;
};

#endif // CAMERA_H
