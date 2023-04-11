#include "framebuffer.h"
#include <iostream>

Framebuffer::Framebuffer(int width, int height, GLenum format, int num_textures, GLenum unit, bool depthAndStencil)
{	
	this->num_textures = num_textures;

	glGenFramebuffers(1, &fbo);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);


	/* Místo kreslení na obrazovku vytvoříme prázdnou texturu, do které budou směřovat barvy pixelů:*/
	/*	For cyklus pro více textur	*/
	for(int i = 0;i < num_textures;i++)
	{
		textures[i] = new Texture(width, height, unit, format);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, textures[i]->texture, 0);
	}

	/*
	 *   Pro hloubku a stencil (s ním se naučíme později) použijeme místo textury rychlejší renderbuffer,
	 *   protože z něj nepotřebujeme číst, s ním si bude grafická karta pracovat jen interně:
	 */

	if(depthAndStencil)
	{
		glGenRenderbuffers(1, &rbo);
		glBindRenderbuffer(GL_RENDERBUFFER, rbo);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
		glBindRenderbuffer(GL_RENDERBUFFER, 0);
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
	}

	if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "Incomplete framebuffer" << std::endl;
		exit(0);
	}

	/* Necheme-li do něj hned kreslit. */
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

}

void Framebuffer::bind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
	if(num_textures)	//zatím jen pro dva color attachmenty
	{
		unsigned int attachments[] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
		glDrawBuffers(num_textures, attachments);
	}
}
void Framebuffer::unbind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Framebuffer::resize(unsigned int width, unsigned int height)	//např při změně velikosti okna
{
	glBindRenderbuffer(GL_RENDERBUFFER, rbo);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);

	for(int i = 0;i < num_textures; i++)
		textures[i]->resize(width, height);

	glViewport(0, 0, width, height);

}
