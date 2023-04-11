#include "objloader.h"
#include <vector>

ObjLoader::ObjLoader(const char* path) : Group()
{
	Shape* shape = NULL;

	printf("Loading ObjLoader: %s\n", path);

	std::vector<glm::vec3> vertex;		//vrcholy
	std::vector<glm::vec2> uv;	//uv
	std::vector<glm::vec3> vnormal;	//normaly

	std::vector<GLfloat> vertex_array;
	std::vector<GLint> index_array;

	int atributes[] = {3, 3, 2, 3};


	GLfloat x, y, z;
	GLint v, t, n;
	int index = 0;

	FILE *f;
	f = fopen(path, "r");
	if(f == NULL)
	{
		printf("Error - Unable to open object : %s", path);
		exit(1);
	}

	while(!feof(f))	//dokud nedojede na konec souboru
	{
		char line[256];
		fgets(line, 256, f);

		//když narazí na "o" na začátku .obj souboru, vytvoř nový objekt grupy
		if(line[0] == 'o' && line[1] == ' ')
		{
			if(shape)
			{
				shape->init(vertex_array.data(), index_array.data(), vertex_array.size() * sizeof(float), index_array.size() * sizeof(float), atributes, sizeof(atributes));
				vertex_array.clear();
				index_array.clear();
				index = 0;
			}
			shape = new Shape();
			add(shape);

			//shape = group->add(new Shape());
		}

		if(line[0] == 'v'  && line[1] == ' ')
		{
			sscanf(line, "v %f %f %f", &x, &y, &z);
			vertex.push_back({x, y, z});
		}
		if(line[0] == 'v'  && line[1] == 't')
		{
			sscanf(line, "vt %f %f", &x, &y);
			uv.push_back({x, y});
		}
		if(line[0] == 'v'  && line[1] == 'n')
		{
			sscanf(line, "vn %f %f %f", &x, &y, &z);
			vnormal.push_back({x, y, z});
		}
		if(line[0] == 'f'  && line[1] == ' ')
		{
			int offset = 2;
			for(int i = 0;i < 3;i++)
			{
				sscanf(line + offset, "%d/%d/%d", &v, &t, &n);
//				printf("%d: %f, %f, %f - ", index / 3, vertex[v - 1].x, vertex[v - 1].y, vertex[v - 1].z);
				vertex_array.push_back(vertex[v - 1].x);
				vertex_array.push_back(vertex[v - 1].y);
				vertex_array.push_back(vertex[v - 1].z);
				vertex_array.push_back(r);
				vertex_array.push_back(g);
				vertex_array.push_back(b);
				vertex_array.push_back(uv[t - 1].x);
				vertex_array.push_back(uv[t - 1].y);
				vertex_array.push_back(vnormal[n - 1].x);
				vertex_array.push_back(vnormal[n - 1].y);
				vertex_array.push_back(vnormal[n - 1].z);

				index_array.push_back(index);
				index++;

				for(unsigned int i = offset; i < strlen(line);i++)
				{
					if(line[offset] == ' ')
					{
						offset++;
						break;
					}
					offset++;
				}
			}
			printf("\n");

		}
	}

	shape->init(vertex_array.data(), index_array.data(), vertex_array.size() * sizeof(float), index_array.size() * sizeof(float), atributes, sizeof(atributes));

	fclose(f);
}
