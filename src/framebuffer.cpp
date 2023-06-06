#include "framebuffer.h"
#include <iostream>

/*
 *   Použití framebufferu je rozličné, takže konstruktor dokáže udělat více
 *   variant lišíci se formátem dat nebo uspořádíním color bufferů. V první
 *   řadě musíme předat velikost framebufferu v pixelech a formát uložených
 *   dat. Formát představuje druh proměnných pro uložení barev, typicky GL_RGB
 *   či GL_RGBA, což povede k vytvoření klasického 8 bitového čísla pro každou
 *   barvu, ale pro kreslení v HDR se např. hodí GL_RGBA16F používající float
 *   hodnoty.
 *
 *   Parametrem num_attachments řekneme, kolik chceme použít bufferů pro barvu.
 *   Výchozí je jeden, ale můžeme chtít i druhý pro kreslení svítících objektů
 *   nebo naopak žádný, pokud místo ploché textury chceme attachnout cubemapu.
 *
 *   Nakonec jednoduše řekneme, zda chceme i buffer hloubky a stencil, které se
 *   vytvoří jako renderbuffer, což je efektivnější, než kreslení do textury,
 *   která se použije u color bufferů, abychom ji pak mohli vzít a dál využít.
 *   Proměnná unit se jen předává do vytvořeného objektu textury.
 */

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

/*
 *   Některé framebuffery slouží jen při inicializaci k přípravě pomocných
 *   textur, takže je vhodné je správně umět uvolnit z paměti grafické karty.
 */
Framebuffer::~Framebuffer()
{
	for(unsigned int i = 0; i < num_textures; i++)
		delete textures[i];

	glDeleteRenderbuffers(1, &rbo);
	glDeleteFramebuffers(1, &fbo);
}

/*
 *   Funkce attach se používá v případě kreslení do cubemapy, kdy je potřeba
 *   postupně přepínat, do které ze šesti textur a také do které úrovně mip
 *   mapy budeme nyní kreslit.
 */
void Framebuffer::attach(Cubemap* cubemap, int side, int mipLevel)
{
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + side, cubemap->texture, mipLevel);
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

void Framebuffer::clear()
{
	bind();

	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}
