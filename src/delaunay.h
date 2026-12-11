#ifndef DELAUNAY_H
#define DELAUNAY_H

#include <vector>
#include <map>
#include <utility>
#include "maillage.h"
#include "delaunay.h"

// ---------- Outils géométriques ----------

// > 0 si A, B, C sont dans le sens trigo, < 0 sinon, = 0 si alignés
double orient(const point& A, const point& B, const point& C);

// Calcule le cercle circonscrit du triangle t (à partir des points de m)
// et le range dans t.cx, t.cy, t.r2.
// À appeler à chaque création de triangle.
void cercle_circonscrit(const maillage& m, triangle& t);

// true si P est strictement dans le cercle circonscrit de t
// (t.cx, t.cy, t.r2 doivent déjà être calculés)
bool dans_cercle(const triangle& t, const point& P);


// Clé unique d'une arête : (plus petit indice, plus grand indice)
std::pair<int,int> cle(int i, int j);

// ---------- Delaunay ----------

// Insère le point d'indice ip (déjà présent dans m._point_maillage)
// dans la triangulation m, en gardant la propriété de Delaunay.
void delaunay(maillage& m, int ip);

#endif // DELAUNAY_H
