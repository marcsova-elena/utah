#include "framebuffer.h"

Framebuffer::Framebuffer(int width, int height)
{	
	glGenFramebuffers(1, &fbo);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);


	/* Místo kreslení na obrazovku vytvoříme prázdnou texturu, do které budou směřovat barvy pixelů:*/
	texture = new Texture(width, height);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture->texture, 0);

	/*
	 *   Pro hloubku a stencil (s ním se naučíme později) použijeme místo textury rychlejší renderbuffer,
	 *   protože z něj nepotřebujeme číst, s ním si bude grafická karta pracovat jen interně:
	 */

	glGenRenderbuffers(1, &rbo);
	glBindRenderbuffer(GL_RENDERBUFFER, rbo);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);

	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

	/* Necheme-li do něj hned kreslit. */
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

}

void Framebuffer::bind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
}

void Framebuffer::unbind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Framebuffer::resize(unsigned int width, unsigned int height)
{
	glBindRenderbuffer(GL_RENDERBUFFER, rbo);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);

	texture->resize(width, height);

	glViewport(0, 0, width, height);

}
