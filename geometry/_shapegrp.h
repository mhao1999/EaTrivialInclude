#ifndef _SHAPEGRP_H
#define _SHAPEGRP_H

#include "EaTrivial_global.h"
#include "_shape.h"

class EATRIVIAL_EXPORT _ShapeGrp : public _Shape
{
public:
    _ShapeGrp();
    _ShapeGrp(std::vector<_Shape*>& children);

    _Shape* deep_clone() override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;
};

#endif // _SHAPEGRP_H
