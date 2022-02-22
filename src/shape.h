#ifndef SHAPE_H
#define SHAPE_H

//pro windowsaky //staci smazat ../include/
#include <../include/GL/glew.h>
#include <../include/GLFW/glfw3.h>
#include <../glm/glm/glm.hpp>
#include <../glm/glm/ext.hpp>

#include "shader.h"

class Shape
{
public:
	Shape();

	glm::vec3 position;
	glm::vec3 scale;
	GLfloat r, g, b;

	GLfloat roll, pitch, yaw; //otočení
	GLuint vertex_array_object;	//vao

	Shape* parent = NULL;

	GLint numShape;

	void init(GLfloat vertex_array[], GLint index_array[], GLint vertexSize, GLint indexSize, int atributes[], int atributesSize);
	virtual void draw(Shader *shader);
	virtual bool isGroup() {return false;}
	void rotate(GLfloat roll, GLfloat pitch, GLfloat yaw);
	void rotate(GLfloat angle, bool roll, bool pitch, bool yaw);
	void setPosition(GLfloat x, GLfloat y, GLfloat z);
	void setPosition(glm::vec3 position);
	void setScale(GLfloat sizeX, GLfloat scaleY, GLfloat scaleZ);
	void setScale(glm::vec3 scale);
	void setScale(GLfloat size);
	void setColor(GLfloat r, GLfloat g, GLfloat b);
	glm::mat4 getMatrix();
};

#endif // SHAPE_H
