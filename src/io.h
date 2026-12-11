#ifndef IO_H
#define IO_H

#include "maillage.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>

void ecrire_points(const std::vector<point>& points, const std::string& nom_fichier);
geom in_geom(const std::string& nom_fichier);
void out_maillage(const maillage m, const std::string& nom_fichier);


#endif