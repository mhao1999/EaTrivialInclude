#ifndef _PATH_H
#define _PATH_H

#include "EaTrivial_global.h"
#include "_geometry.h"

class EATRIVIAL_EXPORT _Path : public _Geometry
{
public:
    _Path();

    virtual ~_Path() {}

    _Path(const _Path& path);

    _Path* deep_clone() override;

    void on_draw(const Graphics2D& graph, double scale = 1.0) override;
};

#endif // _PATH_H
