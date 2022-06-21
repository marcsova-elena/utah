#ifndef OBJLOADER_H
#define OBJLOADER_H

#include "shape.h"

class ObjLoader : public Shape
{
public:
	ObjLoader(const char *path);
	ObjLoader* other;	//pro portaly - dalsi portal
};

#endif // OBJLOADER_H
