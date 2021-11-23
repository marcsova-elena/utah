#ifndef SHADER_H
#define SHADER_H
#include <GL/glew.h>
#include <stdio.h>

class Shader
{
private:
    unsigned int shader_program;
    GLuint compileShader(int GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER,const char *src); //kompiluje zadany shader, na ktery vraci odkaz
    GLuint errorMessage(GLuint shader, const char * message);
    char *readFileIntoString(const char * path);

public:
    void use();
    unsigned int program();
    Shader(const char * vertexPath,const char * fragmentPath);
    //void useShader(glm::mat4 model,glm::mat4 view,glm::mat4 projection); //do argumentu nejake matice
};

#endif // SHADER_H
