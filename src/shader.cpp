#include <iostream>
#include "shader.h"
#include <stdlib.h>
#include <fstream>
#include <sstream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>

using namespace std;

Shader::Shader(const char * vertexShaderSrcFile,const char * fragmentShaderSrcFile){
    std::ostringstream vertexBuffer;
    std::ifstream vertexSrcFile(vertexShaderSrcFile);

    if(vertexSrcFile == NULL){ //nepodarilo se nacist vertex soubor
        printf("Error! Could not open vertexShaderSrcFile\n",);
        exit(-1); // must include stdlib.h
    }

    vertexBuffer << vertexSrcFile.rdbuf();
    vertexShaderSrc = vertexBuffer.str();


    std::ostringstream fragmentBuffer;
    std::ifstream fragmentSrcFile(fragmentShaderSrcFile);

    if(fragmentSrcFile == NULL){ //nepodarilo se nacist fragment soubor
        printf("Error! Could not open vertexShaderSrcFile\n",);
        exit(-1); // must include stdlib.h
    }

    fragmentBuffer << fragmentSrcFile.rdbuf();

    vertexShaderSrc = fragmentBuffer.str();



    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);    //kompilace vertex
    glShaderSource(vertex_shader, 1, &vertex_shader_source, NULL);
    glCompileShader(vertex_shader);

    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &res);
    if(res == 0)
    {
        int len;
        char msg[1024];
        glGetShaderInfoLog(vertex_shader, 1024, &len, msg);

        cout << "Shader compilation error:" << endl;
        cout << msg << endl;
    }

    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_source, NULL);
    glCompileShader(fragment_shader);

    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &res);
    if(res == 0)
    {
        int len;
        char msg[1024];
        glGetShaderInfoLog(fragment_shader, 1024, &len, msg);

        cout << "Shader compilation error:" << endl;
        cout << msg << endl;
    }


}

GLuint &Shader::compileShader(int GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER,const char *src){
    GLuint shader  = glCreateShader(GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER);
    glShaderSource(shader , 1, &src, NULL);
    glCompileShader(shader);

    glGetShaderiv(shader, GL_COMPILE_STATUS, &res);
    if(res == 0){
        int len;
        char msg[1024];
        glGetShaderInfoLog(shader, 1024, &len, msg);

        cout << "Shader compilation error:" << endl;
        cout << msg << endl;
        return -1;
    }
    return &shader;
}

void &Shader::useShader(glm::mat4 model,glm::mat4 view,glm::mat4 projection){
    glUseProgram(shader_program);
    GLint loc = glGetUniformLocation(shader_program, "model");
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(model));
    GLint voc = glGetUniformLocation(shader_program, "view");
    glUniformMatrix4fv(voc, 1, GL_FALSE, glm::value_ptr(view));
    GLint poc = glGetUniformLocation(shader_program, "projection");
    glUniformMatrix4fv(poc, 1, GL_FALSE, glm::value_ptr(projection));
}


