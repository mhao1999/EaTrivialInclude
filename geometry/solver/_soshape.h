#ifndef _SOSHAPE_H
#define _SOSHAPE_H

#include "EaTrivial_global.h"
#include "geometry/_shape.h"

class EATRIVIAL_EXPORT _SoShape : public _Shape
{
public:
    _SoShape();

    _Shape* deep_clone() override;

    virtual const Eigen::Vector3d& getLocation();
    virtual void setLocation(double x, double y, double z);

protected:
    Eigen::Vector3d _location{0.0, 0.0, 0.0};
};

#endif // _SOSHAPE_H
