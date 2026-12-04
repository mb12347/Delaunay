
#include "io.h"

void ecrire_points(const std::vector<point>& points, const std::string& nom_fichier) {
    std::ofstream fichier(nom_fichier);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier " << nom_fichier << "\n";
        return;
    }

    for (const point& p : points) {
        fichier << p.x << " " << p.y << "\n";
    }

    fichier.close();
}

geom in_geom(const std::string& nom_fichier){

    std::ifstream fichier(nom_fichier);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier " << nom_fichier << "\n";
        return;

    }

    std::string ligne;   
      
    
    int i=1;
    int j=0;

    geom G;
    int nb_vertice=0;
    int nb_arete=0;
    int lecture_point=0;
    int lecture_arete=0;

    std::vector<point> pg(0);
    std::vector<arete> ag(0);

    while (std::getline(fichier, ligne)) {   
        std::cout << ligne << "\n";

        if (lecture_point==1)

        {
            fichier >> pg[j].x >> pg[j].y >> ag[j].ref;
            j=j+1;
        }

        if (ligne== "Vertices") 
        {
            fichier >> nb_vertice;
            pg.resize(nb_vertice);
            lecture_point=1;
        }

        if (lecture_arete==1)
        {
            fichier >> ag[j].s[0] >> ag[j].s[1] >> ag[j].ref;
            j=j+1;
        }

        if (ligne=="Edges")

        {
            fichier >> nb_arete;
            pg.resize(nb_arete);
            lecture_arete=1;
            j=0;
        }

        i=i+1;
    }          
    
    fichier.close();

    G._point_geom=pg;
    G._arete_geom=ag;

    return G;

}


void out_maillage(const maillage m,const std::string& nom_fichier){





}