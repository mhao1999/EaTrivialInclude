#ifndef _SVG_H
#define _SVG_H

#include "EaTrivial_global.h"
#include "_vobject.h"

class EATRIVIAL_EXPORT _Svg : public _Vobject
{
public:
    _Svg();

    _Svg* deep_clone() override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;
};

#endif // _SVG_H
