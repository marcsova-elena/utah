#include "box.h"

Box::Box() : Shape() //zadej původní lokaci a barvu
{
    //vao veci
    GLfloat vertex_array[] =
    {
        -1, 1, -1,	   r, g, b,    0, 0,		0, 1, 0,
        1, 1, -1,	   r, g, b,    0, 1,		0, 1, 0,
        1, 1,  1,	   r, g, b,    1, 1,		0, 1, 0,
        -1, 1,  1,	   r, g, b,    1, 0,		0, 1, 0,


        //Buttom face
        -1, -1,-1,	   r, g, b,    0, 0,		0, -1, 0,
        1, -1,-1,	   r, g, b,    0, 1,		0, -1, 0,
        1, -1, 1,	   r, g, b,    1, 1,		0, -1, 0,
        -1, -1, 1,	   r, g, b,    1, 0,		0, -1, 0,

        //Front face
        -1, -1, 1,	   r, g, b,    0, 0,		0, 0, 1,
        1, -1, 1,	   r, g, b,    0, 1,		0, 0, 1,
        1,  1, 1,	   r, g, b,    1, 1,		0, 0, 1,
        -1,  1, 1,	   r, g, b,    1, 0,		0, 0, 1,

        //Back face
        -1, -1, -1,	  r, g, b,     0, 0,		0, 0, -1,
        1, -1, -1,	  r, g, b,     0, 1,		0, 0, -1,
        1,  1, -1,	  r, g, b,     1, 1,		0, 0, -1,
        -1,  1, -1,	  r, g, b,     1, 0,		0, 0, -1,

        //Left face
        1,  -1, -1,	  r, g, b,     0, 0,		1, 0, 0,
        1,   1, -1,	  r, g, b,     0, 1,		1, 0, 0,
        1,   1,  1,	  r, g, b,     1, 1,		1, 0, 0,
        1,  -1,  1,	  r, g, b,     1, 0,		1, 0, 0,

        //Right face
        -1, -1, -1,	  r, g, b,     0, 0,		-1, 0, 0,
        -1,  1, -1,	  r, g, b,     0, 1,		-1, 0, 0,
        -1,  1,  1,	  r, g, b,     1, 1,		-1, 0, 0,
        -1, -1,  1,	  r, g, b,     1, 0,		-1, 0, 0,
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
    //todo : zhezcit, da se to udelat lip, ale jsem lina
    values atributes[] =
    {
        {3, 0},
        {3, 3},
        {2, 6},
        {3, 8}
    };
    init(vertex_array, index_array, sizeof(vertex_array), sizeof(index_array), atributes);
}
