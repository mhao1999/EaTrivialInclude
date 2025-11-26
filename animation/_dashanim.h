#ifndef _DASHANIM_H
#define _DASHANIM_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _DashAnim : public _Anim
{
public:
    _DashAnim(_Shape* obj, double offset, double run_time);

    virtual ~_DashAnim() {}

    _Shape* create_target() override {
        return this->mobject;
    }

    virtual void draw(const Graphics2D& ctx) override;

    void interpolate_mobject(double alpha) override;

private:
    double _dashOffset;
};

#endif // _DASHANIM_H
