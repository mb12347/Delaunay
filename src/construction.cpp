
#include "construction.h"

maillage boite (geom g, double marge)
{   

    maillage m;
    point c1,c2,c3,c4;
    arete b1,b2,b3,b4,b5;
    triangle t1,t2;

    double x,y;

    double xmax=g._point_geom[0].x,ymax=g._point_geom[0].y,xmin=g._point_geom[0].x,ymin=g._point_geom[0].y;

    for (int i=0; i< g._point_geom.size(); i++)
    {
        x=g._point_geom[i].x;
        y=g._point_geom[i].y;

        if (x > xmax)
        {
            xmax=x;
        }

        if (y> ymax)
        {
            ymax=y;
        }

        if (x< xmin)
        {
            xmin=x;
        }
        if (y<ymin)
        {
            ymin=y;
        }       
    }

        c1={xmin-marge,ymin-marge,1};
        c2={xmax+marge,ymin-marge,1};
        c3={xmax+marge,ymax+marge,1};
        c4={xmin-marge,ymax+marge,1};

        m._point_maillage={c1,c2,c3,c4};

        b1={{0,1},1};
        b2={{1,2},1};
        b3={{2,3},1};
        b4={{3,4},1};
        b5={{1,4},0};

        m._arete_maillage={b1,b2,b3,b4};

        t1={{0,1,3},1};
        t2={{1,2,3},2};

        m._triangle_maillage={t1,t2};
        
    return m;
}

maillage construct (geom g)
{
    maillage m;
    int n;

    m=boite(g,1.0);
    n=g._point_geom.size();

    for (int i=0; i<n ; i++ )
    {
        m._point_maillage.push_back(g._point_geom[i]);
        delaunay(m,i);
    }

    return m;

}

int egal_point (point p1, point p2)
    {
        if (p1.x==p2.x && p1.y==p2.y)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

void replace_arete(point p1,point p2, maillage m)

{

     std::map<std::pair<int,int>, int> compteur;

     for (const triangle& t : m._triangle_maillage) {
        if (egal_point(m._point_maillage[t.s[0]],p1) == 1 )
        {
        }
    }
}
