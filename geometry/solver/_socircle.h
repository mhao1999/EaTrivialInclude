#ifndef _SOCIRCLE_H
#define _SOCIRCLE_H

#include "EaTrivial_global.h"
#include "_sopoint.h"

class EATRIVIAL_EXPORT _SoCircle : public _SoShape
{
public:
    _SoCircle();

    _SoCircle(int centerid, double radius);

    _SoPoint* getCenter() const { return _center; }
    double getRadius() const { return _radius; }
    void setCenter(_SoPoint* center);
    void setRadius(double radius);

private:
    _SoPoint* _center;
    int _centerid;
    double _radius = 1.0;

};

#endif // _SOCIRCLE_H
