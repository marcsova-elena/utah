#ifndef SHADER_H
#define SHADER_H
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <stdio.h>

class Shader
{
private:
	unsigned int shader_program;
	GLuint compileShader(int GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER,const char *src); //kompiluje zadany shader, na ktery vraci odkaz
	GLuint errorMessage(GLuint shader, const char * message);
	char *readFileIntoString(const char * path);

public:
	Shader(const char * vertexPath,const char * fragmentPath);

	void changeFloat(float model, char * name);
	void changeInt(int model, char * name);
	void changeMat4(glm::mat4 model, char * name);
	void changeVec3(glm::vec3 model, char * name);
	void changeVec2(glm::vec2 model, char * name);
	void use();
};

#endif // SHADER_H
