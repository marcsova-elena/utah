#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <iostream>

#include "shader.h"

using namespace std;

Shader::Shader(const char * vertexShaderPathToFile,const char * fragmentShaderPathToFile){

    char * vertex = readFileIntoString(vertexShaderPathToFile); //nacteni ze souboru
    char * fragment = readFileIntoString(fragmentShaderPathToFile);

    int res; //kontrolni promenna

    shader_program = glCreateProgram();

    GLuint vertex_shader = compileShader(GL_VERTEX_SHADER,vertex); // do textove promenne zadat zdrojovy kod shaderu
    GLuint fragment_shader = compileShader(GL_FRAGMENT_SHADER,fragment); // do textove promenne zadat zdrojovy kod shaderu

    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);

    glGetProgramiv(shader_program, GL_LINK_STATUS, &res);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    if(res == 0)  errorMessage(shader_program,"Shader linking error: ");

    glValidateProgram(shader_program);
    glGetProgramiv(shader_program, GL_LINK_STATUS, &res);
    if(res == 0)  errorMessage(shader_program, "Shader validation error: ");
}

char * Shader::readFileIntoString(const char * path){
    FILE *file = fopen(path,"r");
    char * buffer;
    int size;

    if(file == NULL){
        printf("Error occured while opening file: ");
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    size = ftell(file);
    rewind(file);
    buffer = new char[size];

    if(fread(buffer, 1, size, file) == 1){
        printf("Error occured while putting into value: ");
    }
    return buffer;
}

GLuint Shader::errorMessage(GLuint shader, const char * message){
    int len;
    char msg[1024];
    glGetShaderInfoLog(shader, 1024, &len, msg);

    cout << message << endl;
    cout << msg << endl;
    return -1;
}

GLuint Shader::compileShader(int GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER,const char *src){
    int res;

    GLuint shader  = glCreateShader(GL_VERTEX_SHADER_or_GL_FRAGMENT_SHADER);
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);

    glGetShaderiv(shader, GL_COMPILE_STATUS, &res);

    if(res == 0)
        errorMessage(shader,"Shader compilation error: ");

    return  shader;
}

void Shader::use(){
    glUseProgram(shader_program);
}

unsigned int Shader::program(){
    return shader_program;
}

//void &Shader::useShader(glm::mat4 model,glm::mat4 view,glm::mat4 projection){
//    glUseProgram(shader_program);
//    GLint loc = glGetUniformLocation(shader_program, "model");
//    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(model));
//    GLint voc = glGetUniformLocation(shader_program, "view");
//    glUniformMatrix4fv(voc, 1, GL_FALSE, glm::value_ptr(view));
//    GLint poc = glGetUniformLocation(shader_program, "projection");
//    glUniformMatrix4fv(poc, 1, GL_FALSE, glm::value_ptr(projection));
//}


