#ifndef _ZOOMINEMPANIM_H
#define _ZOOMINEMPANIM_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _ZoominEmpAnim : public _Anim
{
public:
    _ZoominEmpAnim(_Shape* obj, double offset, double run_time);

    virtual ~_ZoominEmpAnim() {}

    _Shape* create_target() override {
        return this->mobject;
    }

    void begin() override;

    virtual void draw(const Graphics2D& ctx) override;

    void end() override;

    void interpolate(int idx, double alpha, double t) override;
};

#endif // _ZOOMINEMPANIM_H
