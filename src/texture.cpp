#include "texture.h"

Texture::Texture(const char* pathToFile)
{
	glGenTextures(1, &texture);
	/* Abychom mohli s texturou pracovat v dalších voláních, označíme ji jako aktivní. */
	glBindTexture(GL_TEXTURE_2D, texture);

	/*
	 *   UV souřadnice mají základní rozsah od 0 do 1. Ale pokud použijeme větší hodnoty, textura se začne
	 *   opakovat. Zde můžeme určit režim, možnosti: GL_MIRRORED_REPEAT, GL_CLAMP_TO_EDGE, GL_CLAMP_TO_BORDER.
	 *   S a T odpovídá souřadnicím x a y, R by šlo do hloubky. Poslední z možností způsobí, že se textura
	 *   opakovat nebude, potom bychom měli ještě nastavit GL_TEXTURE_BORDER_COLOR na čtyřfloatové pole s barvou.
	 */
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	/* Nastavíme filtr, který vyhledává pixely v textuře. Můžeme ho nastavit zvlášť při pohledu z dálky a z blízka. */
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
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
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	//glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);
}


/*
 * Zavolanim teto funkce na objekt textury danou texturu aktivujes. Textura se bude kreslit na vsechny objekty, dokavad ji neprekreslis jinou texturou.
*/

void Texture::bind()
{
	glBindTexture(GL_TEXTURE_2D, texture);
}
