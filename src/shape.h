#ifndef SHAPE_H
#define SHAPE_H

//pro windowsaky //staci smazat ../include/
#include <../include/GL/glew.h>
#include <../include/GLFW/glfw3.h>
#include <../glm/glm/glm.hpp>
#include <../glm/glm/ext.hpp>

#include "shader.h"
#include "camera.h"

class Shape
{
public:
	glm::vec3 position;
	glm::vec3 scale;
	GLfloat r, g, b;
	GLfloat roll, pitch, yaw; //otočení
	GLuint vertex_array_object;	//vao
	Shape* parent = NULL;
	GLint numShape;

	Shape();

	void init(GLfloat vertex_array[], GLint index_array[], GLint vertexSize, GLint indexSize, int atributes[], int atributesSize);
	virtual void draw(Shader *shader, Camera *cam, glm::mat4 projection);

	Shape* rotate(GLfloat roll, GLfloat pitch, GLfloat yaw);
	Shape* rotate(GLfloat angle, bool roll, bool pitch, bool yaw);
	Shape* setPosition(GLfloat x, GLfloat y, GLfloat z);
	Shape* setPosition(glm::vec3 position);
	Shape* setScale(GLfloat sizeX, GLfloat scaleY, GLfloat scaleZ);
	Shape* setScale(glm::vec3 scale);
	Shape* setScale(GLfloat size);

	Shape* setColor(GLfloat r, GLfloat g, GLfloat b);

	glm::mat4 getMatrix();
};

#endif // SHAPE_H
