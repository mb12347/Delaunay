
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
    geom G;

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier " << nom_fichier << "\n";
        return (G);

    }

    std::string ligne;   
      
    int j;

    int nb_vertice=0;
    int nb_arete=0;
    int lecture_point=0;
    int lecture_arete=0;

    int debut_arete=0;
    int debut_point=0;

    std::vector<point> pg(0);
    std::vector<arete> ag(0);

    while (std::getline(fichier, ligne)) {   
        // std::cout << ligne << "\n";

        if (ligne=="End")
            {
                lecture_point=0;
                lecture_arete=0;
            }

        if (lecture_arete==1)
        {
            std::istringstream lecture(ligne);
            lecture >> ag[j].s[0] >> ag[j].s[1] >> ag[j].ref;
            ag[j].s[0]=ag[j].s[0]-1;
            ag[j].s[1]=ag[j].s[1]-1;
            j=j+1; 
        }

           if (debut_arete==1)
        {
            std::istringstream lecture(ligne);
            lecture >> nb_arete;
            ag.resize(nb_arete);
            lecture_arete=1;
            debut_arete=0;
        }

        if (ligne=="Edges")

        {
            debut_arete=1;
            lecture_point=0;
            j=0;
        }

     
        if (lecture_point==1)

        {
            std::istringstream lecture(ligne);
            lecture >> pg[j].x >> pg[j].y >> pg[j].ref;
            j=j+1;
        }

        if (debut_point==1)
        {
            std::istringstream lecture(ligne);
            lecture >> nb_vertice;
            std::cout << nb_vertice << std::endl ;
            pg.resize(nb_vertice);
            lecture_point=1;
            debut_point=0;
        }

        if (ligne== "Vertices") 
        {
            debut_point=1;
            j=0;
            std::cout << "OK" << std::endl ;

        }

    }          
    
    fichier.close();

    G._point_geom=pg;
    G._arete_geom=ag;

    return (G);

}


void out_maillage(const maillage m,const std::string& nom_fichier){

    std::ofstream fichier(nom_fichier);

    if (!fichier.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir le fichier " << nom_fichier << "\n";
        return;
    }

    fichier<< "MeshVersionFormatted 2"<< "\n";
    fichier<< "Dimension"<< "\n";
    fichier<< "2"<< "\n";
    fichier<< "Vertices"<< "\n";
    int np=m._point_maillage.size();
    fichier<< np<< "\n";
   
    for (int i=0; i< np; i++) {

        fichier<< m._point_maillage[i].x << " " << m._point_maillage[i].y << " " << m._point_maillage[i].ref<< "\n"; 

    }

    int na=m._arete_maillage.size();
    fichier<<"Edges"<< "\n";
    fichier<< na<< "\n";

    for (int i=0; i< na; i++) {

        fichier<< m._arete_maillage[i].s[0]+1 << " " << m._arete_maillage[i].s[1]+1 << " " << m._arete_maillage[i].ref<< "\n"; 

    }

    int nt=m._triangle_maillage.size();
    fichier<<"Triangles"<< "\n";
    fichier<< nt<< "\n";

     for (int i=0; i< nt; i++) {

        fichier<< m._triangle_maillage[i].s[0]+1 << " " << m._triangle_maillage[i].s[1]+1 << " " << m._triangle_maillage[i].s[2]+1 << " " << m._triangle_maillage[i].ref<< "\n"; 

    }

    fichier<< "End" << "\n";

    fichier.close();

}