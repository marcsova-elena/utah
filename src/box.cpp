#include "box.h"

Box::Box(GLfloat positionX, GLfloat positionY, GLfloat positionZ, GLfloat colorR, GLfloat colorG, GLfloat colorB) //zadej původní lokaci a barvu - barva = 0 -1
{
		//x = y = z = 0; //origo pozice
		x = positionX;
		y = positionY;
		z = positionZ;
		sizeX = sizeY = sizeZ = 1; //origo velikost
		roll = pitch = yaw = 0; //origo otočení

		GLfloat vertex_array[] =
		{
				// position	  color			             UV			normál

				//Top face
				-1, 1, -1,	   colorR, colorG, colorB,    0, 0,		0, 1, 0,
				1, 1, -1,	   colorR, colorG, colorB,    0, 1,		0, 1, 0,
				1, 1,  1,	   colorR, colorG, colorB,    1, 1,		0, 1, 0,
				-1, 1,  1,	   colorR, colorG, colorB,    1, 0,		0, 1, 0,

				//Buttom face
				-1, -1,-1,	   colorR, colorG, colorB,    0, 0,		0, -1, 0,
				1, -1,-1,	   colorR, colorG, colorB,    0, 1,		0, -1, 0,
				1, -1, 1,	   colorR, colorG, colorB,    1, 1,		0, -1, 0,
				-1, -1, 1,	   colorR, colorG, colorB,    1, 0,		0, -1, 0,

				//Front face
				-1, -1, 1,	   colorR, colorG, colorB,    0, 0,		0, 0, 1,
				1, -1, 1,	   colorR, colorG, colorB,    0, 1,		0, 0, 1,
				1,  1, 1,	   colorR, colorG, colorB,    1, 1,		0, 0, 1,
				-1,  1, 1,	   colorR, colorG, colorB,    1, 0,		0, 0, 1,

				//Back face
				-1, -1, -1,	  colorR, colorG, colorB,     0, 0,		0, 0, -1,
				1, -1, -1,	  colorR, colorG, colorB,     0, 1,		0, 0, -1,
				1,  1, -1,	  colorR, colorG, colorB,     1, 1,		0, 0, -1,
				-1,  1, -1,	  colorR, colorG, colorB,     1, 0,		0, 0, -1,

				//Left face
				1,  -1, -1,  colorR, colorG, colorB,     0, 0,		1, 0, 0,
				1,   1, -1,  colorR, colorG, colorB,     0, 1,		1, 0, 0,
				1,   1,  1,  colorR, colorG, colorB,     1, 1,		1, 0, 0,
				1,  -1,  1,  colorR, colorG, colorB,     1, 0,		1, 0, 0,

				//Right face
				-1, -1, -1,	  colorR, colorG, colorB,     0, 0,		-1, 0, 0,
				-1,  1, -1,	  colorR, colorG, colorB,     0, 1,		-1, 0, 0,
				-1,  1,  1,	  colorR, colorG, colorB,     1, 1,		-1, 0, 0,
				-1, -1,  1,	  colorR, colorG, colorB,     1, 0,		-1, 0, 0,
		};

		GLint index_array[] =
		{
				//Top face
				0, 1, 2,  0, 2, 3,

				//Buttom face
				4, 5, 6,  4, 6, 7,

				//Front face
				8, 9, 10,  8, 10, 11,

				//Back face
				12, 13, 14,  12, 14, 15,

				//Left face
				16, 17, 18,  16, 18, 19,

				//Right face
				20, 21, 22,  20, 22, 23,
		};

		glGenVertexArrays(1, &vertex_array_object);

		/* Následující příkazy budou pracovat s tímto objektem. */
		glBindVertexArray(vertex_array_object);

		/* Vytvoříme vertex buffer pro data vrcholů. */
		GLuint vertex_buffer_object;
		glGenBuffers(1, &vertex_buffer_object);

		/* Následující příkazy budou pracovat s tímto bufferem. */
		glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object);

		/* Nahrajeme data do paměti grafické karty, v programu pak mohou zaniknout. */
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertex_array), vertex_array, GL_STATIC_DRAW);

		/* Vytvoříme element buffer pro pole indexů. */
		GLuint element_buffer_object;
		glGenBuffers(1, &element_buffer_object);

		/* Následující příkazy budou pracovat s tímto bufferem. */
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer_object);

		/* Nahrajeme data do paměti grafické karty, v programu pak mohou zaniknout. */
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(index_array), index_array, GL_STATIC_DRAW);

		/* Atribut č. 0 = pozice */
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(
								0,                                  // Čís; atributu dle shaderu
								3,                                  // Počet hodnot
								GL_FLOAT,                           // Typ proměnné
								GL_FALSE,                           // Normalizováno?
								11 * sizeof(GLfloat),                // Střída
								(void*)0                            // Posun od začátku bufferu
								);

		/* Atribut č. 1 = barva */
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(
								1,                                  // Číslo atributu dle shaderu
								3,                                  // Počet hodnot
								GL_FLOAT,                           // Typ proměnné
								GL_FALSE,                           // Normalizováno?
								11 * sizeof(GLfloat),                // Střída
								(void*)(3 * sizeof(float))          // Posun od začátku bufferu
								);

		/* Atribut č. 2 = UV souřadice */
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(
								2,                                  // Číslo atributu dle shaderu
								2,                                  // Počet hodnot
								GL_FLOAT,                           // Typ proměnné
								GL_FALSE,                           // Normalizováno?
								11 * sizeof(GLfloat),                // stride
								(void*)(6 * sizeof(float))          // Posun od začátku bufferu
								);

		/* Atribut č. 3 = normál */
		glEnableVertexAttribArray(3);
		glVertexAttribPointer(
								3,                                  // Číslo atributu dle shaderu
								3,                                  // Počet hodnot
								GL_FLOAT,                           // Typ proměnné
								GL_FALSE,                           // Normalizováno?
								11 * sizeof(GLfloat),                // stride
								(void*)(8 * sizeof(float))          // Posun od začátku bufferu
								);
}

void Box::draw() //kresli objekty
{
		/* Aktivuji VAO i se všemi buffery a konfigurací atributů. */
		glBindVertexArray(vertex_array_object);

		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

		/* Zase deaktivuji, ať si ho omylem nepřepíši. */
		glBindVertexArray(0);
}

void Box::rotate(GLfloat roll, GLfloat pitch, GLfloat yaw) //otoč; roll = x, pitch = y, yaw = z - otoč každou osu jak chceš
{
		this->roll = roll;
		this->pitch = pitch;
		this->yaw = yaw;
}

void Box::rotate(GLfloat angle, bool roll, bool pitch, bool yaw) //otoč pouze určitými osami stejným úhlem
{
		if (roll) this->roll = angle;
		if (pitch) this->pitch = angle;
		if (yaw) this->yaw = angle;
}

void Box::position(GLfloat x, GLfloat y, GLfloat z) //umísti na souřadnice
{
		this->x = x;
		this->y = y;
		this->z = z;
}

void Box::scale(GLfloat sizeX, GLfloat sizeY, GLfloat sizeZ) //zvětšení - každý rozměr samostatně - možná deformace
{
		this->sizeX = sizeX;
		this->sizeY = sizeY;
		this->sizeZ = sizeZ;
}

void Box::scale(GLfloat size) //zvětšení všech rozměrů ve stejném poměru
{
		this->sizeX = size;
		this->sizeY = size;
		this->sizeZ = size;
}

glm::mat4 Box::getMatrix() //vytvoření modelové matice - deklarace a pak upravení podle daných transformací
{
		glm::mat4 model = glm::mat4();

		model = glm::rotate(model, glm::radians(float(yaw)), glm::vec3(0, 0, 1)); //otočení kolem osy z = yaw
		model = glm::rotate(model, glm::radians(float(roll)), glm::vec3(1, 0, 0)); //otočení kolem osy x = roll
		model = glm::rotate(model, glm::radians(float(pitch)), glm::vec3(0, 1, 0)); //otočení kolem osy y = pitch

		model = glm::translate(model, glm::vec3(x, y, z)); //umístění na x, y, z

		model = glm::scale(model, glm::vec3(sizeX, sizeY, sizeZ)); //zvětšení ve všech rozměrech

		return model;
}
