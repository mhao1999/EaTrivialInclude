#ifndef _SECTOR_H
#define _SECTOR_H

#include "EaTrivial_global.h"
#include "_arc.h"

class EATRIVIAL_EXPORT _AnnularSector : public _Arc
{
public:
    _AnnularSector(double x, double y,
                   double inner, double outer,
                   double start_angle, double angle,
                   double lnwidth, color strokecolor,
                   color fillcolor, int id);

//    virtual ~_AnnularSector() {}

//    void generate_points(const MatrixXd& ps) override;

protected:

    double _inner_r;
    double _outer_r;
};

class EATRIVIAL_EXPORT _Sector : public _AnnularSector
{
public:
    _Sector(double x, double y, double r,
            double start_angle, double angle,
            double lnwidth, color strokecolor,
            color fillcolor, int id);

    _Sector* deep_clone() override;
};

#endif // _SECTOR_H
