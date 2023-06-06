#include "cubemap.h"

Cubemap::Cubemap(const char *pathToFile, GLenum pUnit)
{
	printf("Loading Cubemap: %s\n", pathToFile);
	glGenTextures(1, &texture);
	glActiveTexture(pUnit);
	this->pUnit = pUnit;
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);	//aktivace textury

	//pro vsechny dimenze
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	/* Nastavíme filtr, který vyhledává pixely v textuře. Můžeme ho nastavit zvlášť při pohledu z dálky a z blízka. */
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	//otoceni textury - vypnuto
	stbi_set_flip_vertically_on_load(false);

	int width, height, nrChannels;
	char filename[150];	//cesta k souboru
	for(int i = 0;i < 6;i++)
	{
		sprintf(filename, pathToFile, i);	//sebere cestu k souboru
		unsigned char *data = stbi_load(filename, &width, &height, &nrChannels, 0);
		if(!data)
		{
			fprintf(stderr, "Cannot load file image %s\nSTB Reason: %s\n", filename, stbi_failure_reason());
			exit(0);
		}
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		stbi_image_free(data);
	}
	//glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
}

/*
 *   Konstruktor pro vytvoření prázdné cubemapy, která se použije jako cíl pro
 *   renderování např. mapy okolí pro odlesky nebo image based lighting.
 */
Cubemap::Cubemap(unsigned int size, GLenum unit, GLenum min_filter)
{
	glActiveTexture(unit);
	pUnit = unit;

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
	for(unsigned int i = 0; i < 6; ++i)
	{
		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F, size, size, 0, GL_RGB, GL_FLOAT, nullptr);
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	/* Min filter je parametrizovaný, protože pro irradiance mapu musí být GL_LINEAR. */
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, min_filter);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	/* Generování mipmap je trik, který přiměje OpenGL alokavat paměti, i když jsme nepředali obrázek. */
	glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
}

void Cubemap::bind()
{
	glActiveTexture(pUnit);
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
}
