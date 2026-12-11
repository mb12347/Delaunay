#ifndef CONSTRUCTION_H
#define CONSTRUCTION_H

#include "delaunay.h"
#include "io.h"


maillage boite (geom g, double marge);
maillage construct (geom g);

int point_dans_t (int i, triangle t);
int trouve_arete(int i1, int i2,std::vector<arete> a);
void replace_arete(int i1,int i2, maillage m);



#endif