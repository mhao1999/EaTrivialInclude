#ifndef _SHOWPARTIAL_H
#define _SHOWPARTIAL_H

#include "EaTrivial_global.h"
#include "_anim.h"
#include "geometry/_vobject.h"

class EATRIVIAL_EXPORT _ShowPartial : public _Anim
{
public:
    _ShowPartial(_Shape* mobject, double offset, double run_time);

    void interpolate_submobject(std::vector<_Shape*> mobs, double alpha) override;

    _Shape* create_target() override;

    virtual std::tuple<double, double> get_bounds(double alpha) {
//        throw NotImplementedException();
        return {0, 0.0};
    }
};

class EATRIVIAL_EXPORT _ShowCreation : public _ShowPartial
{
public:
    _ShowCreation(_Shape* mobject, double offset, double run_time);

    std::tuple<double, double> get_bounds(double alpha) override;
};

#endif // _SHOWPARTIAL_H
