#include <math.h>
#include "sphere.h"
#include <stdlib.h>
#include <iostream>

#define RANGE 3 //z kolika bodu se sklada kazda pulkruznice na povrchu koule

Sphere::Sphere(float radius):Shape(){
    this->radius = radius;
    generate();
    write_triangles(); //zapis indexy, ktere tvori trojuhelniky

    values atributes[] = {
        {3, 0},
        {2, 3},
        {3, 5}
    };

    init( vertex_array, index_array, sizeof(float) * vertexes * 8 , sizeof(int) * indexes * 3,atributes);
    delete []vertex_array;
    delete []index_array;
}

/*
 * Vygeneruje body do vertex_array.
*/

void Sphere::generate(){
    vertexes = (RANGE - 1) * RANGE * 2 + 2; //vrcholu na kouli je RANGE * RANGE * 2, +2 jsou za oba poly koule, 8 zabira kazdy bod

    vertex_array  = new GLfloat[vertexes * 8 ];

    //uchovava, kolikaty vrchol prave zapisuji
    int vertex_index = 0;

    addVert({0,0,1},vertex_index,0,0); //vrchol koule, prvni vrchol

    float delta = M_PI / RANGE; //o kolik se zmeni uhel po jednom pruchodu
    float alpha = delta; // vrchol uz  je pridany, proto neni treba jit od jednicky

    for(int i = 1; i < RANGE; i++){ //jde se od jedne, protoze vrchol uz je pridany; mene nez range - neprida se posledni vrchol, ktery je treba pridat manualne
        float r = sin(alpha);
        float z = cos(alpha); //zetova souradnice
        float beta = 0;

        for(int j = 0; j < 2*RANGE; j++){
            float x = r * cos(beta);
            float y = r * sin(beta);

            addVert({x,y,z}, vertex_index, i / RANGE, j/(2*RANGE));
            std::cout<<x<<" "<<y<<" "<<z<<std::endl;

            beta += delta;
        }
        alpha += delta;
    }
    addVert({0,0,-1},vertex_index,1,1); //konecny vrchol

//    for (int i =0; i < vertexes * 8; i++) {
//        if(!(i%8)) std::cout<<"\n";
//        std::cout<<vertex_array[i]<<" ";
//    }
}

/*
 *
*/

inline int max(int a, int b){
    return a>b? a:b;
}

inline int min(int a, int b){
    return a<b? a:b;
}

void Sphere::write_triangles(){
    indexes = (RANGE - 1) * 2 * 2 * RANGE;

    index_array = new GLint[indexes * 3]; //jeden trojuhelnik zabere tri jednotky

    int index = 0;
    int obvod = RANGE*2; //dokola bodu na kouli

    int T = indexes - 1;//max pocet trojuhelniku

    for(int v = 0; v < RANGE - 1; v++){
        for(int o = 1 + v*obvod; o < RANGE*2 + 1 + v*obvod; o++){
            index_array[index++] = o;
            index_array[index++] = max(0,o - obvod); //tady nemuze dochazet k prechodu na dalsi vrstvu
            index_array[index++] = o + 1 - ((o%obvod)? 0:obvod);
        }
    }

    int i = index;

    //for(int j = 0; j < i; j++)
      //  index_array[index++] = T - index_array[j];

    for(int j  = 0; j < index; j++){
        if(!(j%3)) std::cout<<"\n";
        std::cout<<index_array[j]<<" ";
    }

    fflush(stdout);

}

/*
 * Prida dva nove trojuhelniky do idex_array
*/
//void Sphere::addTriangle(int &vert_index, int current_vertex){ //max_size = posledni index

//    static int r = RANGE*2; //dokola je na kruznici prave RANGE * 2 bodu

//    int next_vertex = ((current_vertex) % r)? current_vertex + 1 : current_vertex + 1 - r;
//    //pokud umistuju posledni trojuhelniky v rade, tak by current_vertex + 1 vrchol sel do dalsi vrstvy, coz nechceme

//    index_array[vert_index++] = current_vertex;
//    index_array[vert_index++] = next_vertex;
//    index_array[vert_index++] = max(current_vertex - r, 0); //do trojuhelniku prida vrchol, ktery je na kouli patro niz; pokud by mel pridat vrchol se zapornym indexem, prida vrchol 0

//    index_array[vert_index++] = current_vertex;
//    index_array[vert_index++] = next_vertex;
//    index_array[vert_index++] = min(next_vertex + r, triangles * 3); //o patro vys, pokud by se mel presahnout index posledniho vrcholu, zada se posledni vrchol
//}

/*
 * Prida novy vrchol do vertex_array.
 * Nepridava barvu vrcholu.
*/
void Sphere::addVert(glm::vec3 pos, int &index, const float uv_x, const float uv_y){

    for(float i:pos) //body
        vertex_array[index++] = i;

    vertex_array[index++] = uv_x;
    vertex_array[index++] = uv_y;

    //normaly - stred je v nule, proto normalovy vektor bodu bude totozny se zapisem bodu,
    //koule je navic jednotkova, proto bude vektor normalizovany

    for(float i:pos)
        vertex_array[index++] = i;
}

