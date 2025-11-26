#ifndef _SWAYANIM_H
#define _SWAYANIM_H

#include "EaTrivial_global.h"
#include "_anim.h"

class EATRIVIAL_EXPORT _SwayAnim : public _Anim
{
public:
    _SwayAnim(_Shape* obj, double offset, double run_time);

    virtual ~_SwayAnim() {}

    _Shape* create_target() override {
        return this->mobject;
    }

    virtual void draw(const Graphics2D& ctx) override;

    void interpolate_mobject(double alpha) override;

private:
    Eigen::Vector3d _position;
    Eigen::Vector3d _velocity;
    double _boundX, _boundY;
};

#endif // _SWAYANIM_H
