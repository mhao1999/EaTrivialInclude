#ifndef _SO_POINT_H
#define _SO_POINT_H

#include "EaTrivial_global.h"
#include "_soshape.h"

class EATRIVIAL_EXPORT _SoPoint : public _SoShape {

public:
    _SoPoint(const Eigen::Vector3d& pos, double lnwidth, PnStyle lntype, color strokecolor, int id);

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;

};


#endif
