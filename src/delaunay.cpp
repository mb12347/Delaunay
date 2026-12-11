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

// Clé d'une arête : (plus petit indice, plus grand indice) pour ne pas avoir de doublons
std::pair<int,int> cle(int i, int j) {
    return {std::min(i, j), std::max(i, j)};
}


// =====================================================================
//  Insertion d'un point (Bowyer-Watson)
// =====================================================================

void delaunay(maillage& m, int ip) {

    std::cout<< "coucou" << std::endl;

    const point& P = m._point_maillage[ip];

    std::map<std::pair<int,int>, int> compteur;   // (clé, valeur) = (arête, nombre d'apparitions dans la cavité)
    std::vector<triangle> garde;                  // triangles conservés + nouveaux triangles

    for (const triangle& t : m._triangle_maillage) {
        //  Création des cavités : on enlève les triangles dont le cercle circonscrit contient P, et on compte leurs arêtes
        if (dans_cercle(t, P) == true)
        {
            compteur[cle(t.s[0], t.s[1])]++;
            compteur[cle(t.s[1], t.s[2])]++;
            compteur[cle(t.s[2], t.s[0])]++;
        }
        else
        {
            garde.push_back(t);
        }
    }


    // --- Étape 2 : bord de la cavité + nouveaux triangles ------------

    // elem.first  = l'arête (paire d'indices de sommets)
    // elem.second = nombre d'apparitions dans la cavité (1 = bord, 2 = intérieur)
    for (const auto& elem : compteur) {
        if (elem.second == 1) { // alors l'arête est sur le bord de la cavité
            triangle nouveau_triangle;

            // Le triangle (sommet1, sommet2, P)
            nouveau_triangle.s[0] = elem.first.first;
            nouveau_triangle.s[1] = elem.first.second;
            nouveau_triangle.s[2] = ip;
            nouveau_triangle.ref  = 0;

            // cle() a trié les indices : on remet le triangle dans le sens trigo
            const point& A = m._point_maillage[nouveau_triangle.s[0]];
            const point& B = m._point_maillage[nouveau_triangle.s[1]];
            if (orient(A, B, P) < 0) {
                std::swap(nouveau_triangle.s[0], nouveau_triangle.s[1]);
            }

            // On remplit le cercle circonscrit du nouveau triangle (cx, cy, r2)
            cercle_circonscrit(m, nouveau_triangle);

            garde.push_back(nouveau_triangle);
            printf("Nouveau triangle : %d %d %d\n", nouveau_triangle.s[0], nouveau_triangle.s[1], nouveau_triangle.s[2]);
        }
        // si elem.second == 2 : arête intérieure, on l'ignore
    }

    // --- Étape 3 : remplacer les triangles du maillage --------------

    m._triangle_maillage = garde;

}
