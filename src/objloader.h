#ifndef OBJLOADER_H
#define OBJLOADER_H

#include "shape.h"

class ObjLoader : public Shape
{
public:
	ObjLoader(const char *path);
};

#endif // OBJLOADER_H
