#ifndef _FADEOUT_H
#define _FADEOUT_H

#include "EaTrivial_global.h"
#include "animation/_anim.h"

class EATRIVIAL_EXPORT _FadeOut : public _Anim
{
public:
    _FadeOut(_Shape* mobject, double offset, double run_time);

    virtual ~_FadeOut() {}

    _Shape* create_target() override;

    void interpolate(int idx, double alpha, double t) override;
};

#endif // _FADEOUT_H
