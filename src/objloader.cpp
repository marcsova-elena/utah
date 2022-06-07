#include "objloader.h"
#include <vector>

ObjLoader::ObjLoader(const char* path) : Shape()
{
	printf("Loading ObjLoader: %s\n", path);

	std::vector<glm::vec3> vertex;		//vrcholy
	std::vector<glm::vec2> uv;	//uv
	std::vector<glm::vec3> vnormal;	//normaly

	std::vector<GLfloat> vertex_array;
	std::vector<GLint> index_array;

	char c;				//character na zacatku radku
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
				vertex_array.push_back(vertex[v-1].x);
				vertex_array.push_back(vertex[v-1].y);
				vertex_array.push_back(vertex[v-1].z);
				vertex_array.push_back(r);
				vertex_array.push_back(g);
				vertex_array.push_back(b);
				vertex_array.push_back(uv[t-1].x);
				vertex_array.push_back(uv[t-1].y);
				vertex_array.push_back(vnormal[n-1].x);
				vertex_array.push_back(vnormal[n-1].y);
				vertex_array.push_back(vnormal[n-1].z);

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
		}
	}

	int atributes[] = {3, 3, 2, 3};
	init(vertex_array.data(), index_array.data(), vertex_array.size() * sizeof(float), index_array.size() * sizeof(float), atributes, sizeof(atributes));

	fclose(f);
}
