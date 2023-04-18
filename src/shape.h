#ifndef SHAPE_H
#define SHAPE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <list>
#include <functional>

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

	std::list<std::function<void(Shader* shader)>> prerender_callback;


	Shape();

	void init(GLfloat vertex_array[], GLint index_array[], GLint vertexSize, GLint indexSize, int atributes[], int atributesSize);
	virtual void draw(Shader *shader, Camera *cam);
	void drawInstanced(Shader* shader, Camera* cam, int instances);	//na kreslení více objektů
	void deleteVao();	//mazání vao, aby se nepřeplňovala ramka - např v cloth simulaci
	virtual void makeDirty();

	Shape* rotate(GLfloat roll, GLfloat pitch, GLfloat yaw);	//setRotation - nastaví a kompletně přepíše rotaci
	Shape* rotate(GLfloat angle, bool roll, bool pitch, bool yaw);
	Shape* deltaRotate(GLfloat roll, GLfloat pitch, GLfloat yaw);	//delta rotace - přičte k rotaci aktuální
	Shape* setPosition(GLfloat x, GLfloat y, GLfloat z);
	Shape* setPosition(glm::vec3 position);
	Shape* move(GLfloat x, GLfloat y, GLfloat z);	//delta změna pozice - přičte k pozici aktuální
	Shape* move(glm::vec3 position);
	Shape* setScale(GLfloat sizeX, GLfloat scaleY, GLfloat scaleZ);	//nastaví a kompletně přepíše škálování
	Shape* setScale(glm::vec3 scale);
	Shape* setScale(GLfloat size);

	Shape* setColor(GLfloat r, GLfloat g, GLfloat b);	//nastaví barvu a kompletně ji přepíše
	Shape* preRender(std::function<void(Shader* shader)> callback);

	glm::mat4 getMatrix();
};

#endif // SHAPE_H
