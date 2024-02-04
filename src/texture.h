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

    TexturePack(const char* path, bool hasOpacity = false, bool hasMetallic = true, bool jpg = true)   //bere cestu ke slozce s texturami
    {
        //nový string, do kterého se zkopíruje path (ta je const)
        std::string basePath(path);
        std::string extension;
        if(jpg) extension = ".jpg";
        else extension = ".png";

        albedo = new Texture((basePath + "basecolor" + extension).c_str());    //.cstr() vraci misto stringu const char*
        normal = new Texture((basePath + "normal" + extension).c_str(), GL_TEXTURE1);
        if(hasMetallic) metallic = new Texture((basePath + "metallic" + extension).c_str(), GL_TEXTURE2);
        else metallic = new Texture("data/black.jpg", GL_TEXTURE2);
        roughness = new Texture((basePath + "roughness" + extension).c_str(), GL_TEXTURE3);
        ao = new Texture((basePath + "ambientOcclusion" + extension).c_str(), GL_TEXTURE4);
        if(hasOpacity) opacity = new Texture((basePath + "opacity" + extension).c_str(), GL_TEXTURE5);
        else opacity = new Texture("data/white.jpg", GL_TEXTURE5);
        depth = new Texture((basePath + "height.png").c_str(), GL_TEXTURE6);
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
