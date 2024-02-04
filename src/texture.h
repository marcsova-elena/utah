#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include <cstring>
#include <string>
#include "stb_image.h"

class Texture
{
private:
public:
	unsigned int texture;
	GLenum pUnit;
	GLenum format;

	Texture(const char *pathToFile, GLenum pUnit = GL_TEXTURE0, GLint reuse = GL_REPEAT);
	Texture(int texWidth, int texHeight, GLenum pUnit = GL_TEXTURE0, GLenum format = GL_RGB);

	void bind();
	void resize(int texWidth, int texHeight);

};

struct TexturePack
{
	Texture* albedo;
	Texture* normal;
	Texture* metallic;
	Texture* roughness;
	Texture* ao;
	Texture* opacity;
	Texture* depth;

    TexturePack(const char* path, bool hasOpacity = false, bool hasAo = true)   //bere cestu ke slozce s texturami
    {
        //nový string, do kterého se zkopíruje path (ta je const)
        std::string basePath(path);

        albedo = new Texture((basePath + "albedo.jpg").c_str());    //.cstr() vraci misto stringu const char*
        normal = new Texture((basePath + "normal.jpg").c_str());
        metallic = new Texture((basePath + "metallic.jpg").c_str());
        roughness = new Texture((basePath + "roughness.jpg").c_str());
        if(hasAo) ao = new Texture((basePath + "ao.jpg").c_str());
        else ao = new Texture("data/black.jpg");
        if(hasOpacity) opacity = new Texture((basePath + "opacity.jpg").c_str());
        else opacity = new Texture("data/white.jpg");
        depth = new Texture((basePath + "height.png").c_str());
    }
    ~TexturePack()
    {
        delete albedo;
        delete normal;
        delete metallic;
        delete roughness;
        delete ao;
        delete opacity;
        delete depth;
    }
};

#endif // TEXTURE_H
