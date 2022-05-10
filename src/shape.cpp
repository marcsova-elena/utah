#include "shape.h"

Shape::Shape()
{
	position = {0.0, 0.0, 0.0};
	r = g = b = 1;	//prvotni barva je bila
	roll = pitch = yaw = 0;
	scale.x = scale.y = scale.z = 1;
}
void Shape::init(GLfloat vertex_array[], GLint index_array[], GLint vertexSize, GLint indexSize, int atributes[], int atributesSize)
{
	numShape = indexSize/sizeof(GLint);

	glGenVertexArrays(1, &vertex_array_object);

	glBindVertexArray(vertex_array_object);	/* Následující příkazy budou pracovat s tímto objektem. */

	/* Vytvoříme vertex buffer pro data vrcholů. */
	GLuint vertex_buffer_object;
	glGenBuffers(1, &vertex_buffer_object);

	glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object);		/* Následující příkazy budou pracovat s tímto bufferem. */
	glBufferData(GL_ARRAY_BUFFER, vertexSize, vertex_array, GL_STATIC_DRAW);	/* Nahrajeme data do paměti grafické karty, v programu pak mohou zaniknout. */

	/* Vytvoříme element buffer pro pole indexů. */
	GLuint element_buffer_object;
	glGenBuffers(1, &element_buffer_object);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, element_buffer_object);	/* Následující příkazy budou pracovat s tímto bufferem. */
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexSize, index_array, GL_STATIC_DRAW);	/* Nahrajeme data do paměti grafické karty, v programu pak mohou zaniknout. */

	/* Atribut č. 0 = pozice */
	//todo: jine typy, nemit valueSum jako konstantu, 11 se da spravit
	int valueSum = 0;
	int maxSum = 0;
	int n = atributesSize/sizeof(atributes[0]);
	for(int i = 0;i < n;i++)
		maxSum+=atributes[i];
	for(int i = 0;i < n;i++)
	{
		glEnableVertexAttribArray(i);
		glVertexAttribPointer(
					i,                               // Čís; atributu dle shaderu
					atributes[i],                  // Počet hodnot
					GL_FLOAT,                           // Typ proměnné
					GL_FALSE,                           // Normalizováno?
					maxSum * sizeof(GLfloat),                // Střída
					(void*)(valueSum * sizeof(float))                            // Posun od začátku bufferu
					);
		valueSum += atributes[i];
	}

}

void Shape::drawInstanced(Shader* shader, Camera* cam, int instances){
	//zmena promennych v shaderu
	shader->changeMat4(cam->view,"view");
	shader->changeMat4(cam->projection,"projection");
	shader->changeMat4(getMatrix(), "model");

	glBindVertexArray(vertex_array_object);	/*	aktivace vao	*/

	glDrawElementsInstanced(GL_TRIANGLES, numShape, GL_UNSIGNED_INT, 0, instances);

	glBindVertexArray(0);	//deaktivace
}

void Shape::draw(Shader* shader, Camera* cam)
{
	//zmena promennych v shaderu
	shader->changeMat4(cam->view,"view");
	shader->changeMat4(cam->projection,"projection");
	shader->changeMat4(getMatrix(), "model");

	glBindVertexArray(vertex_array_object);	/*	aktivace vao	*/

	glDrawElements(GL_TRIANGLES, numShape, GL_UNSIGNED_INT, 0);

	glBindVertexArray(0);	//deaktivace
}
Shape* Shape::rotate(GLfloat roll, GLfloat pitch, GLfloat yaw) //otoč; roll = x, pitch = y, yaw = z - otoč každou osu jak chceš
{
	/* ehm hosi, trosku se tu neco nepovedlo */
	this->roll = roll;
	this->pitch = pitch;
	this->yaw = yaw;
	makeDirty();
	return this;
}

Shape* Shape::rotate(GLfloat angle, bool roll, bool pitch, bool yaw) //otoč pouze určitými osami stejným úhlem
{
	if (roll) this->roll = angle;
	if (pitch) this->pitch = angle;
	if (yaw) this->yaw = angle;
	makeDirty();
	return this;
}

Shape *Shape::deltaRotate(GLfloat delta_roll, GLfloat delta_pitch, GLfloat delta_yaw){
	this->roll += delta_roll;
	this->pitch += delta_pitch;
	this->yaw += delta_yaw;
	makeDirty();
	return this;
}

Shape* Shape::setPosition(GLfloat x, GLfloat y, GLfloat z) //umísti na souřadnice
{
	position.x = x;
	position.y = y;
	position.z = z;
	makeDirty();
	return this;
}
Shape* Shape::setPosition(glm::vec3 position) //dalsi moznost umisteni pres vector
{
	this->position = position;
	makeDirty();
	return this;
}
Shape* Shape::setScale(GLfloat sizeX, GLfloat sizeY, GLfloat sizeZ) //zvětšení - každý rozměr samostatně - možná deformace
{
	scale.x = sizeX;
	scale.y = sizeY;
	scale.z = sizeZ;
	makeDirty();
	return this;
}
Shape* Shape::setScale(glm::vec3 size)
{
	scale = size;
	makeDirty();
	return this;
}

Shape* Shape::setScale(GLfloat size) //zvětšení všech rozměrů ve stejném poměru
{
	scale.x = scale.y = scale.z = size;
	makeDirty();
	return this;
}
Shape* Shape::setColor(GLfloat r, GLfloat g, GLfloat b)	//nastaveni barvy tremi glfloaty
{
	this->r = r;
	this->g = g;
	this->b = b;
	return this;
}
OBB Shape::getOBB()	//ziskani informaci k naslednemu vypocitani kolize
{
	OBB obb;
	glm::mat4 mat4 = getMatrix();
	obb.pos = mat4 * glm::vec4(0, 0, 0, 1);
	glm::mat3 size = glm::mat3(mat4);

	obb.axisX = glm::normalize(size * glm::vec3{1, 0, 0});
	obb.axisY = glm::normalize(size * glm::vec3{0, 1, 0});
	obb.axisZ = glm::normalize(size * glm::vec3{0, 0, 1});

	obb.size.x = glm::length(size[0]);
	obb.size.y = glm::length(size[1]);
	obb.size.z = glm::length(size[2]);

	return obb;
}
OBP Shape::getOBP()
{
	OBP obp;
	glm::mat4 mat4 = getMatrix();
	obp.pos = mat4 * glm::vec4(0, 0, 0, 1);
	glm::mat3 size = glm::mat3(mat4);

	obp.axisX = glm::normalize(size * glm::vec3{1, 0, 0});
	obp.axisY = glm::normalize(size * glm::vec3{0, 1, 0});
	obp.axisZ = glm::normalize(size * glm::vec3{0, 0, 1});

	obp.axisN = glm::normalize(size * glm::vec3{0, 1, 1});
	obp.axisW = glm::normalize(size * glm::vec3{-1, 1, 0});
	obp.axisS = glm::normalize(size * glm::vec3{0, 1, -1});
	obp.axisE = glm::normalize(size * glm::vec3{1, 1, 0});

	obp.size.x = glm::length(size[0]);
	obp.size.y = glm::length(size[1]);
	obp.size.z = glm::length(size[2]);

	return obp;
}
void Shape::makeDirty()
{
	dirty = true;
}

glm::mat4 Shape::getMatrix() //vytvoření modelové matice - deklarace a pak upravení podle daných transformací
{
	if(dirty){

		glm::mat4 model = glm::mat4();

		model = glm::translate(model, position); //umístění na x, y, z

		model = glm::rotate(model, glm::radians(float(roll)), glm::vec3(0, 0, 1)); //otočení kolem osy z = yaw
		model = glm::rotate(model, glm::radians(float(pitch)), glm::vec3(1, 0, 0)); //otočení kolem osy x = roll
		model = glm::rotate(model, glm::radians(float(yaw)), glm::vec3(0, 1, 0)); //otočení kolem osy y = pitch

		/*
		 * Škálování musí být před rotací (=v kódu poslední), aby se objekt nezdeformoval.
		 */
		model = glm::scale(model, scale); //zvětšení ve všech rozměrech
		matrix = parent? parent->getMatrix() * model : model;
	}
	return matrix;
}
