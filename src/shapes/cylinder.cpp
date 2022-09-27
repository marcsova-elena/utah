#include "cylinder.h"

Cylinder::Cylinder() : Shape()
{

}


void generate(){
	const int width = 10;
	const int height = 10;


	vertexes = width*height;

	vertex_array  = new GLfloat[vertexes * 17];
	index_array = new GLint[vertexes * 3]; //tady nejak upravit k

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

			z += 2/height;
			uv_y += 1/height;
		}

		alpha += (2*M_PI)/width;
		uv_x += 1/width;
	}

	//generate indexes

	n = 0;


}

