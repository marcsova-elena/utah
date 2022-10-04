#include "cylinder.h"

Cylinder::Cylinder(int width, int height) : Shape()
{
	this->generate(height, width);
}


void Cylinder::generate(int height, int width){

	int triangles = (width - 1)*(height - 1)*2; //(width - 1)*(height - 1) = pocet obdelnicku, *2 = kazdy obdelnicek ma 2 trojuhelnicky

	vertexes = width*height;

	GLfloat vertex_array [vertexes * 17];
	GLint index_array [triangles*3]; //pro kazdy triangle jsou 3 body

	int n = 0; //absolute index

	float alpha = 0;

	float uv_x = 0;

	for(int w = 0;  w < width; w++){
		float x = sin(alpha);
		float y = cos(alpha);

		float z = -1;

		float uv_y = 0;

		for(int h = 0; h < height; h++){

			vertex_array[n++] = x;
			vertex_array[n++] = y;
			vertex_array[n++] = z;

			vertex_array[n++] = r;
			vertex_array[n++] = g;
			vertex_array[n++] = b;

			//uv
			vertex_array[n++] = uv_x;
			vertex_array[n++] = uv_y;

			//normala
			vertex_array[n++] = x;
			vertex_array[n++] = y;
			vertex_array[n++] = 0;

			//tangenta
			//vektor kolmy na normalu v rovine valce - staci prohodit souradnice a znamenko
			vertex_array[n++] = -y;
			vertex_array[n++] = x;
			vertex_array[n++] = 0;

			//bitangenta
			vertex_array[n++] = 0;
			vertex_array[n++] = 0;
			vertex_array[n++] = 1;

			z += 2/double(height - 1); //mezer je o jedna mene, nez pocet
			uv_y += 1/double(height - 1);
		}

		alpha += (2*M_PI)/double(width - 1);
		uv_x += 1/double(width -1);
	}

	n = 0;
	int i = 0;

	int tri = 0;
	for(int w = 0; w < width -1; ++w){
		for(int h = 0; h < height - 1; ++h){
			tri++;
			index_array[n++] = i;
			index_array[n++] = i + 1;
			index_array[n++] = i + height;

			index_array[n++] = i + 1;
			index_array[n++] = i + height;
			index_array[n++] = i + height + 1;
			i++;
		}
		i++;
	}

	int atributes [] =  {3, 3, 2, 3, 3, 3};

	init(vertex_array, index_array, sizeof(vertex_array), sizeof(index_array), atributes, sizeof(atributes));
}

