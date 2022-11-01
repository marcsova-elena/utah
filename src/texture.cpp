#include "texture.h"

Texture::Texture(const char* pathToFile, GLenum pUnit, GLint reuse)
{
	printf("Loading Texture: %s\n", pathToFile);
	glGenTextures(1, &texture);

	//aktivuje texturu
	glActiveTexture(pUnit);
	this->pUnit = pUnit;
	glBindTexture(GL_TEXTURE_2D, texture);

	//jen dva smery
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, reuse);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, reuse);

	/* Nastavíme filtr, který vyhledává pixely v textuře. Můžeme ho nastavit zvlášť při pohledu z dálky a z blízka. */
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	//flip textury
	stbi_set_flip_vertically_on_load(true);

	/* Nahrajeme obrázek z disku do paměti. */
	int width, height, nrChannels;
	unsigned char *data = stbi_load(pathToFile, &width, &height, &nrChannels, 0);
	if(!data)
	{
		fprintf(stderr, "Cannot load file image %s\nSTB Reason: %s\n", pathToFile, stbi_failure_reason());
		exit(0);
	}

	/* Nahrajeme obrázek do textury v grafické kartě a vygenerujeme mipmapy. */
	glTexImage2D(GL_TEXTURE_2D, 0, nrChannels == 3 ? GL_RGB : (nrChannels == 4 ? GL_RGBA : GL_RED), width, height, 0, nrChannels == 3 ? GL_RGB : (nrChannels == 4 ? GL_RGBA : GL_RED), GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 8.0f);
	stbi_image_free(data);
}

//aktivovani textury
void Texture::bind()
{
	glActiveTexture(pUnit);
	glBindTexture(GL_TEXTURE_2D, texture);
}
