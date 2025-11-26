#ifndef _GEOMETRY_H
#define _GEOMETRY_H

#include "EaTrivial_global.h"
#include "_vobject.h"

class EATRIVIAL_EXPORT _Geometry : public _Vobject
{
public:
    _Geometry() {}

    _Geometry(double x, double y, int rows, int cols);

    virtual void draw(const Graphics2D& graph) override;
};

#endif // _GEOMETRY_H
