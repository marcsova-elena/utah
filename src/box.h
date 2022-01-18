#ifndef BOX_H
#define BOX_H
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/ext.hpp>


class Box
{
public:

	GLfloat x, y, z; //origo pozice
	GLfloat sizeX, sizeY, sizeZ; //velikost

	GLfloat roll, pitch, yaw; //otočení

	GLuint vertex_array_object;

	Box(GLfloat positionX, GLfloat positionY, GLfloat positionZ, GLfloat colorR, GLfloat colorG, GLfloat colorB);

	void draw();
	void rotate(GLfloat roll, GLfloat pitch, GLfloat yaw);
	void rotate(GLfloat angle, bool roll, bool pitch, bool yaw);
	void position(GLfloat x, GLfloat y, GLfloat z);
	void scale(GLfloat sizeX, GLfloat scaleY, GLfloat scaleZ);
	void scale(GLfloat size);

	glm::vec3 color;
	glm::mat4 getMatrix();

};

#endif // BOX_H
