//#ifndef SHAPE_H
//#define SHAPE_H

//#include <GL/glew.h>
//#include <GLFW/glfw3.h>
//#include <glm/glm.hpp>
//#include <glm/ext.hpp>

//class Shape
//{
//public:
//		GLfloat x, y, z; //origo pozice
//		GLfloat sizeX, sizeY, sizeZ; //velikost

//		GLfloat roll, pitch, yaw; //otočení

//		GLuint vertex_array_object;

//		Shape(GLfloat positionX, GLfloat positionY, GLfloat positionZ, GLfloat colorR, GLfloat colorG, GLfloat colorB);

//		void draw();
//		void rotate(GLfloat roll, GLfloat pitch, GLfloat yaw);
//		void rotate(GLfloat angle, bool roll, bool pitch, bool yaw);
//		void position(GLfloat x, GLfloat y, GLfloat z);
//		void scale(GLfloat sizeX, GLfloat scaleY, GLfloat scaleZ);
//		void scale(GLfloat size);

//		glm::mat4 getMatrix();
//};

//#endif // SHAPE_H


#ifndef SHAPE_H
#define SHAPE_H

//pro windowsaky //staci smazat ../include/
#include <../include/GL/glew.h>
#include <../include/GLFW/glfw3.h>
#include <../glm/glm/glm.hpp>
#include <../glm/glm/ext.hpp>

class Shape
{
public:
	Shape(glm::vec3 position);

	glm::vec3 position;
	glm::vec3 scale;
	GLfloat r, g, b;

	GLfloat roll, pitch, yaw; //otočení
	GLuint vertex_array_object;	//vao

	GLint numShape;

	void init(GLint vertex_array[], GLint index_array[], GLint vertexSize, GLint indexSize);
	void draw();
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
