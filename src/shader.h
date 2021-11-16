#ifndef SHADER_H
#define SHADER_H
#include <GL/glew.h>


class Shader
{
private:
    //char * vertexShaderSrc;
    //char * fragmentShaderSrc;
    unsigned int shader_program;
    GLuint & compileShader(int GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER,const char *src); //kompiluje zadany shader, na ktery vraci odkaz
public:
    Shader(const char * vertexShaderSrcFile,const char * fragmentShaderSrcFile);
    void useShader(glm::mat4 model,glm::mat4 view,glm::mat4 projection); //do argumentu nejake matice

};

#endif // SHADER_H
