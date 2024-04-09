#ifndef SHADER_H
#define SHADER_H
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <stdio.h>
#include "texture.h"
#include "cubemap.h"

class Shader
{
private:
	unsigned int shader_program;
	GLuint compileShader(int GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER,const char *src); //kompiluje zadany shader, na ktery vraci odkaz
	GLuint errorMessage(GLuint shader, const char * message);
	char *readFileIntoString(const char * path);

public:
	Shader(const char * vertexPath, const char * fragmentPath);

	void changeFloat(float model, const char * name);
	void changeInt(int model, const char * name);
	void changeBool(bool model, const char * name);
	void changeMat4(glm::mat4 model, const char *name);
	void changeVec3(glm::vec3 model, const char * name);
	void changeVec3Array(glm::vec3 vec, const char* name, int n);
	void changeVec2(glm::vec2 model, const char * name);
	void texture(Texture* texture, const char *name);
	void texture(Cubemap* cubemap, const char *name);
	void texture(TexturePack* texturepack);
	void use();
};

#endif // SHADER_H
