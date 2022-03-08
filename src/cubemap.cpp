#include "cubemap.h"

Cubemap::Cubemap(const char *pathToFile)
{
	glGenTextures(1, &texture);
	/* Abychom mohli s texturou pracovat v dalších voláních, označíme ji jako aktivní. */
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	/* Nastavíme filtr, který vyhledává pixely v textuře. Můžeme ho nastavit zvlášť při pohledu z dálky a z blízka. */
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	//flip textury
	stbi_set_flip_vertically_on_load(false);

	/* Nahrajeme obrázek z disku do paměti. */
	int width, height, nrChannels;
	char filename[150];
	for(int i = 0;i < 6;i++)
	{
		sprintf(filename, pathToFile, i);
		unsigned char *data = stbi_load(filename, &width, &height, &nrChannels, 0);
		//error check
		if(!data)
		{
			fprintf(stderr, "Cannot load file image %s\nSTB Reason: %s\n", pathToFile, stbi_failure_reason());
			exit(0);
		}
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		stbi_image_free(data);
	}
	//glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
}

void Cubemap::bind()
{
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
}
