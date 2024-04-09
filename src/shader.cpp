#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <iostream>

#include "shader.h"

using namespace std;

Shader::Shader(const char * vertexShaderPathToFile, const char * fragmentShaderPathToFile)
{
	printf("Loading Shader: %s\n", vertexShaderPathToFile);
	printf("Loading Shader: %s\n", fragmentShaderPathToFile);

	char * vertex = readFileIntoString(vertexShaderPathToFile); //nacteni shaderu ze souboru

	char * fragment = readFileIntoString(fragmentShaderPathToFile);

	int res; //kontrolni promenna

	shader_program = glCreateProgram();

	printf("%s\n",vertexShaderPathToFile);
	GLuint vertex_shader = compileShader(GL_VERTEX_SHADER,vertex); //kompilovani vertex shaderu
	printf("%s\n",fragmentShaderPathToFile);
	GLuint fragment_shader = compileShader(GL_FRAGMENT_SHADER,fragment); //kompilovani fragment shaderu

	delete vertex;
	delete fragment;

	glAttachShader(shader_program, vertex_shader);
	glAttachShader(shader_program, fragment_shader);
	glLinkProgram(shader_program); //linkovani

	glGetProgramiv(shader_program, GL_LINK_STATUS, &res); //

	glDeleteShader(vertex_shader);  //smaz nepotrebne shadery
	glDeleteShader(fragment_shader);

	if(res == 0)  errorMessage(shader_program,"Shader linking error: "); //chyba pri linkovani

	glValidateProgram(shader_program);
	glGetProgramiv(shader_program, GL_LINK_STATUS, &res);

	if(res == 0)  errorMessage(shader_program, "Shader validation error: ");

}

char * Shader::readFileIntoString(const char * path)
{
	FILE *file = fopen(path,"rb");
	char * buffer;
	int size;

	if(file == NULL){
		printf("Error occured while opening file: %s ", path);
		exit(1);
	}

	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);
	buffer = new char[size + 1];
	if(!buffer)
	{
		printf("Can't alocate memory\n");
		exit(1);
	}
	printf("Size of file: %d\n", size);

	if(fread(buffer, 1, size, file) == 1){
		printf("Error occured while putting into value: ");
	}
	buffer[size] = 0;
	return buffer;
}

GLuint Shader::errorMessage(GLuint shader, const char * message)
{
	int len;
	char msg[1024];
	glGetShaderInfoLog(shader, 1024, &len, msg);

	cout << message << endl;
	cout << msg << endl;
	return -1;
}

GLuint Shader::compileShader(int GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER,const char *src)
{
	int res;

	GLuint shader  = glCreateShader(GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER);
	glShaderSource(shader, 1, &src, NULL);
	glCompileShader(shader);

	glGetShaderiv(shader, GL_COMPILE_STATUS, &res);

	if(res == 0)
	{
		printf("%s\n", src);
		errorMessage(shader,"Shader compilation error: ");
		exit(1);
	}

	return  shader;
}

void Shader::changeMat4(glm::mat4 model, const char* name)	//pred zmenou uniform promenne zavolat shader use
{
	GLint loc = glGetUniformLocation(shader_program, name); //najde promennou name
	glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(model));
}

void Shader::changeVec3(glm::vec3 vec, const char* name)//zmen uniform promennou vec3
{
	GLint loc = glGetUniformLocation(shader_program, name);
	glUniform3f(loc, vec.x, vec.y, vec.z);
}
void Shader::changeVec3Array(glm::vec3 vec, const char* name, int n)
{
	char str[128];
	sprintf(str, name, n);
	changeVec3(vec, str);
}
void Shader::changeFloat(float model, const char * name)	 //zmen uniform promennou float
{
	GLint loc = glGetUniformLocation(shader_program, name);
	glUniform1f(loc, model);
}
void Shader::changeInt(int model, const char *name)
{
	GLint loc = glGetUniformLocation(shader_program, name);
	glUniform1i(loc, model);
}
void Shader::changeBool(bool model, const char *name)
{
	GLint loc = glGetUniformLocation(shader_program, name);
	glUniform1i(loc, model);
}
void Shader::changeVec2(glm::vec2 vec, const char * name)
{
	GLint loc = glGetUniformLocation(shader_program, name);
	glUniform2f(loc, vec.x, vec.y);
}
void Shader::texture(Texture *texture, const char* name)
{
	texture->bind();
	GLint loc = glGetUniformLocation(shader_program, name);
	glUniform1i(loc, texture->pUnit - GL_TEXTURE0);
}
void Shader::texture(Cubemap *cubemap, const char *name)
{
	cubemap->bind();
	GLint loc = glGetUniformLocation(shader_program, name);
	glUniform1i(loc, cubemap->pUnit - GL_TEXTURE0);
}
void Shader::texture(TexturePack *texturepack)
{
	this->texture(texturepack->albedo, "albedoMap");
	this->texture(texturepack->normal, "normalMap");
	this->texture(texturepack->metallic, "metallicMap");
	this->texture(texturepack->roughness, "roughnessMap");
	this->texture(texturepack->ao, "aoMap");
	this->texture(texturepack->opacity, "opacityMap");
	this->texture(texturepack->depth, "depthMap");
}
void Shader::use()
{
	glUseProgram(shader_program);
}
