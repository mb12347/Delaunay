#include "maillage.h"

maillage boite (geom g, int ref, double marge)
{   

    maillage m;
    point c1,c2,c3,c4;
    arete b1,b2,b3,b4,b5;
    triangle t1,t2;

    double x,y;

    double xmax=0.,ymax=0.,xmin=0.,ymin=0.;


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

        c1.x=xmin-marge;
        c1.y=ymin-marge;
        c2.x=xmax+marge;
        c2.y=ymin-marge;
        c3.x=xmax+marge;
        c4.y=xmax+marge;
        c4.x=xmin-marge;
        c4.y=ymax+marge;

        m._point_maillage={c1,c2,c3,c4};

        b1.p1=c1;
        b1.p2=c2;
        b2.p1=c2;
        b2.p2=c3;
        b3.p1=c3;
        b3.p2=c4;
        b4.p1=c4;
        b4.p2=c1;

        b5.p1=c2;
        b5.p2=c4;

        m._arete_maillage={b1,b2,b3,b4};

        t1.a1=b1;
        t1.a2=b5;
        t1.a3=b4;

        t2.a1=b2;
        t2.a2=b3;
        t2.a3=b5;

        m._triangle_maillage={t1,t2};
        
    return m
}
