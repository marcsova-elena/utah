#undef __STRICT_ANSI__
#include <math.h>
#include "sphere.h"
#include <stdlib.h>

#define RANGE 100 //z kolika bodu se sklada kazda pulkruznice na povrchu koule

Sphere::Sphere(float radius){
    this->radius = radius;
    generate();
}

GLfloat *Sphere::generate(){

    vertex_array  = new GLfloat[( RANGE * RANGE * 2 + 2 ) * 8 ];   //vrcholu na kouli je RANGE * RANGE * 2, +2 jsou za oba poly koule, 8 zabira kazdy bod
    index_array = new GLfloat[RANGE * RANGE * 2 * 2]; //kazdy bod v prostrednich radach ma dva "vlastni" trojuhelniky

    //int max_size = RANGE * RANGE * 2 * 2;

     //kolikaty vrchol prave zapisuji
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
            //addTriangle(vertex_index, );

            beta += delta;
        }
        alpha += delta;
    }

    addVert({0,0,-1},vertex_index,1,1); //konecny vrchol
    //addIndex();
}

int max(int a, int b){
    return a>b? a:b;
}

int min(int a, int b){
    return a<b? a:b;
}


void Sphere::addTriangle(int &vert_index, int max_size, int n_th){ //max_size = posledni index

    int r = RANGE*2; //dokola je na kouli RANGE * 2 bodu
    int next_vertex = ((n_th) % r)? n_th + 1 : n_th + 1 - r; //pokud umistuju posledni trojuhelniky v rade, tak by n_th + 1 vrchol sel do dalsi vrstvy

    index_array[vert_index++] = n_th;
    index_array[vert_index++] = next_vertex;
    index_array[vert_index++] = max(n_th - r, 0); //o patro niz

    index_array[vert_index++] = n_th;
    index_array[vert_index++] = next_vertex;
    index_array[vert_index++] = min(n_th + r, max_size); //o patro vys

}
void Sphere::addVert(glm::vec3 pos, int &index, const float uv_x, const float uv_y){

    for(float i:pos) //body
        vertex_array[index++] = i;

    vertex_array[index++] = uv_x;
    vertex_array[index++] = uv_y;

    for(float i:pos) //normaly - stred je v nule, proto normalovy vektor bodu bude totozny se zapisem bodu, koule je navic jednotkova, proto bude vektor normalizovany
        vertex_array[index++] = i;
}

