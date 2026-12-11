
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
        b4={{3,0},1};
        b5={{1,3},0};

        m._arete_maillage={b1,b2,b3,b4};

        t1={{0,1,3},1};
        t2={{1,2,3},2};

        cercle_circonscrit(m,t1);
        cercle_circonscrit(m,t2);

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
        delaunay(m, m._point_maillage.size() - 1);
    }
    // for (int i = 0; i < m._triangle_maillage.size(); i++)
    // {
    //     if (trouve_arete(m._triangle_maillage[i].s[0], m._triangle_maillage[i].s[1], m._arete_maillage) != -1)
    //     {
    //         arete a;
    //         a.s[0] = m._triangle_maillage[i].s[0];
    //         a.s[1] = m._triangle_maillage[i].s[1];
    //         a.ref = 0;
    //         m._arete_maillage.push_back(a);
    //     }   
    //     if (trouve_arete(m._triangle_maillage[i].s[1], m._triangle_maillage[i].s[2], m._arete_maillage) != -1)
    //     {
    //         arete a;
    //         a.s[0] = m._triangle_maillage[i].s[1];
    //         a.s[1] = m._triangle_maillage[i].s[2];
    //         a.ref = 0;
    //         m._arete_maillage.push_back(a);
    //     }
    //     if (trouve_arete(m._triangle_maillage[i].s[2], m._triangle_maillage[i].s[0], m._arete_maillage) != -1)
    //     {
    //         arete a;
    //         a.s[0] = m._triangle_maillage[i].s[2];      
    //         a.s[1] = m._triangle_maillage[i].s[0];
    //         a.ref = 0;
    //         m._arete_maillage.push_back(a);
    //     }

    // }
    return m;
}

int point_dans_t (int i, triangle t)
{
    if (t.s[0]==i || t.s[1]==i || t.s[2]==i)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int trouve_arete(int i1, int i2,std::vector<arete> a)
{
    for (int i=0; i<a.size(); i++)
    {
        if (a[i].s[0]== i1 && a[i].s[1]==i2)
        {
            return(i);
        }
    }
    return -1;

}




void replace_arete(int i1,int i2, maillage m)

{
    int ind;

    std::map<std::pair<int,int>, int> compteur;

     for (const triangle& t : m._triangle_maillage) {
        if (point_dans_t(i1,t)==1 or point_dans_t(i2,t))
        {
            compteur[cle(t.s[0], t.s[1])]++;
            compteur[cle(t.s[1], t.s[2])]++;
            compteur[cle(t.s[2], t.s[0])]++;
        }
    }

    for (const auto& elem : compteur) {
        if (elem.second == 2) 
        {
            ind=trouve_arete(elem.first.first,elem.first.second,m._arete_maillage);
            m._arete_maillage[ind].s[0]=std::min(i1,i2);
            m._arete_maillage[ind].s[1]=std::max(i1,i2);
        }
    }

}
