#ifndef SHAPE_H
#define SHAPE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "shader.h"
#include "camera.h"

struct OBB
{
	glm::vec3 pos;
	glm::vec3 size;
	glm::vec3 axisX, axisY, axisZ;
};
struct OBP
{
	glm::vec3 pos;
	glm::vec3 size;
	glm::vec3 axisX, axisY, axisZ;
	glm::vec3 axisN, axisS, axisW, axisE;
};
struct OBS
{
	glm::vec3 pos;
	float radius;
};

class Shape
{
private:
	bool dirty = true;
	glm::mat4 matrix;
	OBB obb;
	GLuint vertex_buffer_object;
	GLuint element_buffer_object;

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
	virtual void draw(Shader *shader, Camera *cam);
	void drawInstanced(Shader* shader, Camera* cam, int instances);
	void deleteVao();
	virtual void makeDirty();

	Shape* rotate(GLfloat roll, GLfloat pitch, GLfloat yaw);
	Shape* rotate(GLfloat angle, bool roll, bool pitch, bool yaw);
	Shape* rotate(glm::vec3 angle);
	Shape* deltaRotate(GLfloat roll, GLfloat pitch, GLfloat yaw);
	Shape* setPosition(GLfloat x, GLfloat y, GLfloat z);
	Shape* setPosition(glm::vec3 position);
	Shape* move(GLfloat x, GLfloat y, GLfloat z);	//delta change of postition
	Shape* move(glm::vec3 position);
	Shape* setScale(GLfloat sizeX, GLfloat scaleY, GLfloat scaleZ);
	Shape* setScale(glm::vec3 scale);
	Shape* setScale(GLfloat size);

	Shape* setColor(GLfloat r, GLfloat g, GLfloat b);

	glm::mat4 getMatrix();
};

#endif // SHAPE_H
