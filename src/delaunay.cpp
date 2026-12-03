#include "delaunay.h"

#include <cmath>
#include <iostream>

/* Outils géométriques */


double orient(const point& A, const point& B, const point& C) {
    return (B.x-A.x)*(C.y-A.y) - (B.y-A.y)*(C.x-A.x);
}

void cercle_circonscrit(const maillage& m, triangle& t) {
    const point& A = m._point_maillage[t.s[0]];
    const point& B = m._point_maillage[t.s[1]];
    const point& C = m._point_maillage[t.s[2]];

    double a2 = A.x*A.x + A.y*A.y;
    double b2 = B.x*B.x + B.y*B.y;
    double c2 = C.x*C.x + C.y*C.y;
    double D  = 2*orient(A, B, C);

    t.cx = ( a2*(B.y - C.y) + b2*(C.y - A.y) + c2*(A.y - B.y) ) / D;
    t.cy = ( a2*(C.x - B.x) + b2*(A.x - C.x) + c2*(B.x - A.x) ) / D;
    t.r2 = (A.x - t.cx)*(A.x - t.cx) + (A.y - t.cy)*(A.y - t.cy);
}

bool dans_cercle(const triangle& t, const point& P) {
    // Distance au carré entre P et le centre du cercle
    double dx = P.x - t.cx;
    double dy = P.y - t.cy;
    double d2 = dx*dx + dy*dy;

    // Strictement dedans
    return d2 < t.r2;
}

std::pair<int,int> cle(int i, int j) {
    return {std::min(i, j), std::max(i, j)};
}

// =====================================================================
//  Insertion d'un point (Bowyer-Watson)
// =====================================================================

void delaunay(maillage& m, int ip) {

    const point& P = m._point_maillage[ip];

    std::map<std::pair<int,int>, int> compteur;   // arête -> nb d'apparitions dans la cavité
    std::vector<triangle> garde;                  // triangles conservés + nouveaux triangles

    // --- Étape 1 : trouver la cavité ---------------------------------
    // Pour chaque triangle t de m._triangle_maillage :
    //   - si P est dans son cercle circonscrit (dans_cercle(t, P)) :
    //       t fait partie de la cavité -> compter ses 3 arêtes dans 'compteur'
    //   - sinon : t est conservé -> l'ajouter à 'garde'

    // TODO


    // --- Étape 2 : bord de la cavité + nouveaux triangles ------------
    // Pour chaque arête du compteur :
    //   - si elle apparaît 1 seule fois, elle est sur le bord de la cavité
    //       -> créer le triangle (sommet1, sommet2, ip)
    //       -> le remettre dans le sens trigo si besoin (orient < 0 => swap)
    //       -> calculer son cercle : cercle_circonscrit(m, nouveau_triangle)
    //       -> l'ajouter à 'garde'
    //   - si elle apparaît 2 fois, elle est intérieure : on l'ignore

    // TODO


    // --- Étape 3 : remplacer les triangles du maillage --------------

    // TODO
}
