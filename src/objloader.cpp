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
			GLint offset = 2; //posun o "f "
			GLint v[4], t[4], n[4];
			bool jen3vrcholy = false;

			/* naskenuj celý řádek a zjisti, jestli to má 3 nebo 4 vrcholy*/
			for (int i = 0; i < 4; i++)
			{
				sscanf(line + offset, "%d/%d/%d", &v[i], &t[i], &n[i]);

				for(unsigned int j = offset; j <= strlen(line); j++) //posuň se za další mezeru
				{
					if(i == 2 && j == strlen(line)) //pokud jsi po 3. vrcholu na konci řádku
						jen3vrcholy = true;

					if(line[offset] == ' ')
					{
						offset++;
						break;
					}
					offset++;
				}
			}

			/* načti vrcholy 0, 1, 2 */
			for(int i = 0; i < 3; i++)
			{
				vertex_array.push_back(vertex[v[i] - 1].x);
				vertex_array.push_back(vertex[v[i] - 1].y);
				vertex_array.push_back(vertex[v[i] - 1].z);
				vertex_array.push_back(r);
				vertex_array.push_back(g);
				vertex_array.push_back(b);
				vertex_array.push_back(uv[t[i] - 1].x);
				vertex_array.push_back(uv[t[i] - 1].y);
				vertex_array.push_back(vnormal[n[i] - 1].x);
				vertex_array.push_back(vnormal[n[i] - 1].y);
				vertex_array.push_back(vnormal[n[i] - 1].z);

				index_array.push_back(index);
				index++;
			}

			/* načti vrcholy 0, 2, 3 */
			if (!jen3vrcholy)
			{
				for(int i = 0; i < 4; i++)
				{
					vertex_array.push_back(vertex[v[i] - 1].x);
					vertex_array.push_back(vertex[v[i] - 1].y);
					vertex_array.push_back(vertex[v[i] - 1].z);
					vertex_array.push_back(r);
					vertex_array.push_back(g);
					vertex_array.push_back(b);
					vertex_array.push_back(uv[t[i] - 1].x);
					vertex_array.push_back(uv[t[i] - 1].y);
					vertex_array.push_back(vnormal[n[i] - 1].x);
					vertex_array.push_back(vnormal[n[i] - 1].y);
					vertex_array.push_back(vnormal[n[i] - 1].z);

					index_array.push_back(index);
					index++;

					/* po vrcholu 0 je na řadě vrchol 2 (přeskakuješ vrchol 1) */
					if (i == 0)
						i++;
				}
			}
		}
	}

	shape->init(vertex_array.data(), index_array.data(), vertex_array.size() * sizeof(float), index_array.size() * sizeof(float), atributes, sizeof(atributes));

	fclose(f);
}
